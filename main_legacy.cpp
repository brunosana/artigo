// Renderizador de cenas 3D simples com OpenGL.
//
// Uso:    ./renderer cena.txt
// Saída:  result_p.jpg (projeção em perspectiva)
//         result_o.jpg (projeção ortográfica)
//
// Formato do arquivo:
//   <N>
//   <w>(<x>,<y>,<z>)(<r>,<g>,<b>,<a>)(<s>)      (N linhas)
//
// Tipos de objeto (w) e a forma 3D correspondente:
//   SQUARE   -> cubo     (aresta = s)
//   TRIANGLE -> pirâmide (base quadrada de lado s e altura s)
//   CIRCLE   -> esfera   (diâmetro = s)
//
// Modelos OBJ: se o tipo começar com "$", o texto entre o "$" e o primeiro "("
// é o caminho de um arquivo .obj, que é carregado e desenhado na posição, cor e
// escala informadas. Exemplo:
//   $modelos/coelho.obj(0,0,0)(1,0.5,0.2,1)(2)
// O caminho é procurado primeiro ao lado do arquivo de cena e depois a partir do
// diretório atual. Suporta v, vn e f (triângulos ou polígonos convexos, índices
// negativos, formatos v, v/vt, v//vn e v/vt/vn).
// O shading vem do próprio modelo: materiais do .mtl referenciado por "mtllib"
// (Kd = cor, Ks/Ns = brilho especular, d/Tr = transparência), normais "vn" e
// grupos de suavização "s". A cor (r,g,b,a) da linha é ignorada para modelos OBJ
// (mas o campo continua obrigatório no formato). Texturas (map_*) não são suportadas.
//
// Cores: valores entre 0 e 1. Se algum componente for maior que 1,
// a cor inteira é interpretada como 0-255.
//
// Cada objeto recebe, acima dele, uma letra branca (A, B, C, ... na ordem do
// arquivo; depois do Z o alfabeto recomeça no A). As letras são desenhadas com
// uma fonte vetorial própria, sem dependência de bibliotecas de texto.
//
// Dependências: GLFW, GLEW, OpenGL (perfil de compatibilidade) e stb_image_write.h
// Compilar (Linux):
//   g++ -std=c++17 -O2 main.cpp -o renderer -lglfw -lGLEW -lGL

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ============================================================================
// Configurações
// ============================================================================

namespace config {
constexpr int   kImageWidth        = 600;
constexpr int   kImageHeight       = 600;
constexpr float kFieldOfViewDeg    = 45.0f;  // FOV vertical da perspectiva
constexpr float kFramingMargin     = .8f;  // folga ao redor da cena
constexpr int   kJpgQuality        = 95;
constexpr float kPi                = 3.14159265358979f;
constexpr float kBackgroundShade   = .1f;  // fundo cinza escuro (letras brancas legíveis)
constexpr const char* kOutputPerspective  = "_perspective.jpg";
constexpr const char* kOutputOrthographic = "_orthographic.jpg";
bool kDrawGrid = false;
std::string kCurrentIndex = "01";

// Câmera: gira em torno do centro da cena para que o volume dos objetos apareça.
constexpr float kCameraYawDeg      = .0f;  // rotação horizontal
constexpr float kCameraPitchDeg    = .0f;  // inclinação (positivo = vista de cima)

// Modelos OBJ: true = centraliza o modelo na origem e redimensiona para que a maior
// dimensão da caixa envolvente seja 1 (assim a escala <s> tem o mesmo significado
// dos primitivos). false = usa as coordenadas do arquivo OBJ como estão, apenas
// multiplicadas pela escala <s>.
constexpr bool  kNormalizeObjModels = true;

// Esfera: resolução da malha.
constexpr int   kSphereStacks      = 32;     // divisões de polo a polo
constexpr int   kSphereSlices      = 64;     // divisões ao redor do eixo

// Iluminação: luz direcional fixa em relação à câmera (vem de cima, à esquerda e da frente).
constexpr float kLightDirection[4] = {-0.4f, 0.7f, 1.0f, 0.0f};
constexpr float kLightDiffuse      = 0.85f;
constexpr float kLightAmbient      = 0.35f;

// Objetos com alpha a partir deste valor são tratados como opacos.
constexpr float kOpaqueAlphaThreshold = 0.999f;

// Rótulos: altura e distância ao objeto são proporcionais ao tamanho da cena.
constexpr float kLabelHeightRatio  = 0.12f;  // altura da letra / raio da cena
constexpr float kLabelGapRatio     = .1f;   // espaço entre objeto e letra / altura da letra
constexpr float kLabelStrokePx     = 3.0f;   // espessura do traço branco (pixels)
constexpr float kLabelOutlinePx    = 7.0f;   // espessura do contorno preto (pixels)
}  // namespace config

// ============================================================================
// Modelo de dados
// ============================================================================

struct Vec3 {
    float x = 0.0f, y = 0.0f, z = 0.0f;
};

struct Color {
    float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
};

enum class ShapeType { Cube, Pyramid, Sphere, Mesh };

// Material de um modelo OBJ (arquivo .mtl).
struct Material {
    Color diffuse{0.8f, 0.8f, 0.8f, 1.0f};  // Kd + alpha (d ou 1-Tr)
    float specular[3] = {0.0f, 0.0f, 0.0f}; // Ks
    float shininess   = 0.0f;               // Ns convertido para a faixa do OpenGL (0-128)
};

// Trecho contíguo da malha que usa um mesmo material.
struct MeshPart {
    Material material;
    size_t   firstVertex = 0;
    size_t   vertexCount = 0;
};

// Malha carregada de um arquivo OBJ, como "sopa" de triângulos (3 vértices por
// triângulo), pronta para glDrawArrays. Compartilhada entre objetos que usam o
// mesmo arquivo.
struct Mesh {
    std::vector<float>    positions;   // x,y,z por vértice
    std::vector<float>    normals;     // x,y,z por vértice
    std::vector<MeshPart> parts;       // um trecho por troca de material
    float boundingRadius = 0.5f;       // raio da esfera (centrada na origem) que contém a malha
    bool  translucent    = false;      // algum material tem alpha < 1

    size_t vertexCount() const { return positions.size() / 3; }
};

struct SceneObject {
    ShapeType type = ShapeType::Cube;
    std::shared_ptr<const Mesh> mesh;  // usado apenas quando type == ShapeType::Mesh
    Vec3      position;
    Color     color;
    float     scale = 1.0f;
};

using Scene = std::vector<SceneObject>;

enum class ProjectionType { Perspective, Orthographic };

// Raio da menor esfera (centrada no objeto) que contém a forma de tamanho 1.
float unitBoundingRadius(ShapeType type) {
    switch (type) {
        case ShapeType::Cube:    return 0.5f * std::sqrt(3.0f);  // meia diagonal do cubo
        case ShapeType::Pyramid: return 0.5f * std::sqrt(3.0f);  // cantos da base
        case ShapeType::Sphere:  return 0.5f;
        case ShapeType::Mesh:    return 0.5f;  // o raio real vem da malha (ver objectExtent)
    }
    return 0.5f;
}

// Distância máxima do centro do objeto até qualquer ponto dele, em unidades do mundo.
float objectExtent(const SceneObject& object) {
    if (object.type == ShapeType::Mesh && object.mesh) {
        return object.mesh->boundingRadius * object.scale;
    }
    return unitBoundingRadius(object.type) * object.scale;
}

// ============================================================================
// Grid
// ============================================================================
void drawGrid(float halfSize = 20.0f, float step = .5f, bool highlightAxes = true) {
    if (step <= 0.0f || halfSize <= 0.0f) return;

    // Salva se a iluminação estava ativa e desativa para não alterar as cores do grid
    GLboolean lightingEnabled = glIsEnabled(GL_LIGHTING);
    if (lightingEnabled) {
        glDisable(GL_LIGHTING);
    }

    glBegin(GL_LINES);

    for (float i = -halfSize; i <= halfSize + 0.0001f; i += step) {
        // Evita problemas de ponto flutuante perto de zero
        float coord = (i > -0.0001f && i < 0.0001f) ? 0.0f : i;
        float deltaZ = -1.0f;

        // Linhas paralelas ao eixo Z (variam em X)
        if (highlightAxes && coord == 0.0f && false) {
            glColor3f(0.2f, 0.2f, 0.8f); // Eixo Z em azul
        } else {
            glColor3f(0.45f, 0.45f, 0.45f); // Cor padrão do grid
        }
        glVertex3f(coord, deltaZ, -halfSize);
        glVertex3f(coord, deltaZ,  halfSize);

        // Linhas paralelas ao eixo X (variam em Z)
        if (highlightAxes && coord == 0.0f && false) {
            glColor3f(0.8f, 0.2f, 0.2f); // Eixo X em vermelho
        } else {
            glColor3f(0.45f, 0.45f, 0.45f); // Cor padrão do grid
        }
        glVertex3f(-halfSize, deltaZ, coord);
        glVertex3f( halfSize, deltaZ, coord);
    }

    glEnd();

    // Restaura o estado de iluminação anterior
    if (lightingEnabled) {
        glEnable(GL_LIGHTING);
    }
}

// ============================================================================
// Matemática vetorial mínima
// ============================================================================

namespace vec {

Vec3 subtract(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

float length(const Vec3& v) { return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

Vec3 normalize(const Vec3& v) {
    const float len = length(v);
    if (len <= 0.0f) return v;
    return {v.x / len, v.y / len, v.z / len};
}

}  // namespace vec

// ============================================================================
// Leitura do arquivo de cena
// ============================================================================

namespace obj_loader {

std::string trim(const std::string& text) {
    const size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

float clamp(float value, float low, float high) { return std::min(std::max(value, low), high); }

using MaterialLibrary = std::map<std::string, Material>;

// Lê um .mtl e acrescenta seus materiais à biblioteca.
void loadMaterials(const std::filesystem::path& path, MaterialLibrary& library) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Aviso: nao foi possivel abrir o arquivo de materiais: " << path.string()
                  << " (usando cor padrao)\n";
        return;
    }

    Material* current = nullptr;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream stream(line);
        std::string tag;
        stream >> tag;

        if (tag == "newmtl") {
            std::string name;
            std::getline(stream >> std::ws, name);
            current = &library[trim(name)];
            *current = Material{};
        } else if (!current) {
            continue;
        } else if (tag == "Kd") {
            float r, g, b;
            if (stream >> r >> g >> b) {
                current->diffuse.r = clamp(r, 0.0f, 1.0f);
                current->diffuse.g = clamp(g, 0.0f, 1.0f);
                current->diffuse.b = clamp(b, 0.0f, 1.0f);
            }
        } else if (tag == "Ks") {
            float r, g, b;
            if (stream >> r >> g >> b) {
                current->specular[0] = clamp(r, 0.0f, 1.0f);
                current->specular[1] = clamp(g, 0.0f, 1.0f);
                current->specular[2] = clamp(b, 0.0f, 1.0f);
            }
        } else if (tag == "Ns") {
            float ns;
            if (stream >> ns) current->shininess = clamp(ns * 128.0f / 1000.0f, 0.0f, 128.0f);
        } else if (tag == "d") {
            float d;
            if (stream >> d) current->diffuse.a = clamp(d, 0.0f, 1.0f);
        } else if (tag == "Tr") {
            float tr;
            if (stream >> tr) current->diffuse.a = clamp(1.0f - tr, 0.0f, 1.0f);
        }
        // Ka, Ke, illum, map_* etc. são ignorados.
    }
}

// Vértice de uma face: índices crus do OBJ (0 = ausente).
struct FaceVertex {
    int position = 0;
    int normal   = 0;
};

// Converte um índice do OBJ (base 1; negativo = relativo ao fim) para base 0.
size_t resolveIndex(int raw, size_t count) {
    const long long index = raw > 0 ? static_cast<long long>(raw) - 1
                                    : static_cast<long long>(count) + raw;
    if (raw == 0 || index < 0 || index >= static_cast<long long>(count)) {
        throw std::runtime_error("indice fora do intervalo");
    }
    return static_cast<size_t>(index);
}

// Formatos aceitos: v, v/vt, v//vn, v/vt/vn.
FaceVertex parseFaceVertex(const std::string& token) {
    FaceVertex vertex;
    const size_t firstSlash = token.find('/');
    vertex.position = std::stoi(token.substr(0, firstSlash));
    if (firstSlash != std::string::npos) {
        const size_t secondSlash = token.find('/', firstSlash + 1);
        if (secondSlash != std::string::npos && secondSlash + 1 < token.size()) {
            vertex.normal = std::stoi(token.substr(secondSlash + 1));
        }
    }
    return vertex;
}

// Triângulo já com índices resolvidos (base 0). normal < 0 = o arquivo não informa vn.
struct Triangle {
    size_t    position[3];
    long long normal[3];
    unsigned  smoothingGroup;  // 0 = sem suavização (normal da face)
    size_t    material;        // índice em `used` (0 = material padrão)
};

// Centraliza/redimensiona (se configurado), calcula o raio envolvente e a translucidez.
void finalizeMesh(Mesh& mesh) {
    const size_t count = mesh.vertexCount();

    if (config::kNormalizeObjModels) {
        Vec3 low{mesh.positions[0], mesh.positions[1], mesh.positions[2]};
        Vec3 high = low;
        for (size_t i = 0; i < count; ++i) {
            const float* v = &mesh.positions[i * 3];
            low  = {std::min(low.x, v[0]),  std::min(low.y, v[1]),  std::min(low.z, v[2])};
            high = {std::max(high.x, v[0]), std::max(high.y, v[1]), std::max(high.z, v[2])};
        }
        const Vec3 center{(low.x + high.x) * 0.5f, (low.y + high.y) * 0.5f, (low.z + high.z) * 0.5f};
        const float largest = std::max({high.x - low.x, high.y - low.y, high.z - low.z});
        const float factor  = largest > 0.0f ? 1.0f / largest : 1.0f;

        for (size_t i = 0; i < count; ++i) {
            float* v = &mesh.positions[i * 3];
            v[0] = (v[0] - center.x) * factor;
            v[1] = (v[1] - center.y) * factor;
            v[2] = (v[2] - center.z) * factor;
        }
    }

    float radius = 0.0f;
    for (size_t i = 0; i < count; ++i) {
        const float* v = &mesh.positions[i * 3];
        radius = std::max(radius, std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]));
    }
    mesh.boundingRadius = std::max(radius, 1e-3f);

    for (const MeshPart& part : mesh.parts) {
        if (part.material.diffuse.a < config::kOpaqueAlphaThreshold) mesh.translucent = true;
    }
}

std::shared_ptr<const Mesh> load(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Nao foi possivel abrir o modelo OBJ: " + path);

    const std::filesystem::path objectDir = std::filesystem::path(path).parent_path();

    std::vector<Vec3> positions, normals;
    std::vector<Triangle> triangles;

    MaterialLibrary library;                   // materiais lidos dos mtllib
    std::vector<Material> used{Material{}};    // materiais usados (0 = padrão)
    std::map<std::string, size_t> usedIndex;
    std::vector<std::string> warnedMaterials;
    size_t   currentMaterial = 0;
    unsigned currentGroup    = 0;

    std::string line;
    int lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        std::istringstream stream(line);
        std::string tag;
        stream >> tag;

        try {
            if (tag == "v") {
                Vec3 p;
                if (!(stream >> p.x >> p.y >> p.z)) throw std::runtime_error("vertice invalido");
                positions.push_back(p);
            } else if (tag == "vn") {
                Vec3 n;
                if (!(stream >> n.x >> n.y >> n.z)) throw std::runtime_error("normal invalida");
                normals.push_back(n);
            } else if (tag == "mtllib") {
                std::string names;
                std::getline(stream >> std::ws, names);
                names = trim(names);
                std::error_code ignored;
                if (std::filesystem::exists(objectDir / names, ignored)) {
                    loadMaterials(objectDir / names, library);  // nome inteiro (pode ter espaços)
                } else {
                    std::istringstream list(names);              // ou vários nomes separados por espaço
                    std::string name;
                    while (list >> name) loadMaterials(objectDir / name, library);
                }
            } else if (tag == "usemtl") {
                std::string name;
                std::getline(stream >> std::ws, name);
                name = trim(name);
                const auto found = library.find(name);
                if (found == library.end()) {
                    if (std::find(warnedMaterials.begin(), warnedMaterials.end(), name) ==
                        warnedMaterials.end()) {
                        warnedMaterials.push_back(name);
                        std::cerr << "Aviso: material \"" << name << "\" nao encontrado em " << path
                                  << " (usando cor padrao)\n";
                    }
                    currentMaterial = 0;
                } else {
                    const auto entry = usedIndex.emplace(name, used.size());
                    if (entry.second) used.push_back(found->second);
                    currentMaterial = entry.first->second;
                }
            } else if (tag == "s") {
                std::string value;
                stream >> value;
                currentGroup = (value.empty() || value == "off" || value == "0")
                                   ? 0u : static_cast<unsigned>(std::stoul(value));
            } else if (tag == "f") {
                std::vector<FaceVertex> face;
                std::string token;
                while (stream >> token) face.push_back(parseFaceVertex(token));
                if (face.size() < 3) throw std::runtime_error("face com menos de 3 vertices");

                // Triangulação em leque (correta para polígonos convexos).
                for (size_t i = 1; i + 1 < face.size(); ++i) {
                    const FaceVertex* corners[3] = {&face[0], &face[i], &face[i + 1]};
                    Triangle triangle{};
                    for (int k = 0; k < 3; ++k) {
                        triangle.position[k] = resolveIndex(corners[k]->position, positions.size());
                        triangle.normal[k] = corners[k]->normal != 0
                            ? static_cast<long long>(resolveIndex(corners[k]->normal, normals.size()))
                            : -1;
                    }
                    triangle.smoothingGroup = currentGroup;
                    triangle.material       = currentMaterial;
                    triangles.push_back(triangle);
                }
            }
            // Demais tags (vt, o, g, comentários...) são ignoradas.
        } catch (const std::exception& error) {
            throw std::runtime_error("Erro em " + path + " (linha " + std::to_string(lineNumber) +
                                     "): " + error.what());
        }
    }

    if (triangles.empty()) {
        throw std::runtime_error("O modelo OBJ nao possui faces: " + path);
    }

    // Normal da face sem normalizar (o comprimento é proporcional à área: pondera a suavização).
    const auto rawFaceNormal = [&](const Triangle& t) {
        return vec::cross(vec::subtract(positions[t.position[1]], positions[t.position[0]]),
                          vec::subtract(positions[t.position[2]], positions[t.position[1]]));
    };

    // Grupos de suavização: soma as normais das faces que compartilham vértice e grupo.
    std::map<std::pair<size_t, unsigned>, Vec3> smoothed;
    for (const Triangle& t : triangles) {
        if (t.smoothingGroup == 0) continue;
        const Vec3 faceNormal = rawFaceNormal(t);
        for (int k = 0; k < 3; ++k) {
            if (t.normal[k] >= 0) continue;
            Vec3& sum = smoothed[{t.position[k], t.smoothingGroup}];
            sum = {sum.x + faceNormal.x, sum.y + faceNormal.y, sum.z + faceNormal.z};
        }
    }

    auto mesh = std::make_shared<Mesh>();
    size_t lastMaterial = static_cast<size_t>(-1);
    for (const Triangle& t : triangles) {
        if (mesh->parts.empty() || t.material != lastMaterial) {
            MeshPart part;
            part.material    = used[t.material];
            part.firstVertex = mesh->vertexCount();
            mesh->parts.push_back(part);
            lastMaterial = t.material;
        }

        const Vec3 flatNormal = vec::normalize(rawFaceNormal(t));
        for (int k = 0; k < 3; ++k) {
            Vec3 normal = flatNormal;
            if (t.normal[k] >= 0) {
                normal = normals[static_cast<size_t>(t.normal[k])];
            } else if (t.smoothingGroup != 0) {
                const Vec3 sum = smoothed[{t.position[k], t.smoothingGroup}];
                if (vec::length(sum) > 0.0f) normal = vec::normalize(sum);
            }
            const Vec3& position = positions[t.position[k]];
            mesh->positions.insert(mesh->positions.end(), {position.x, position.y, position.z});
            mesh->normals.insert(mesh->normals.end(), {normal.x, normal.y, normal.z});
        }
        mesh->parts.back().vertexCount += 3;
    }

    finalizeMesh(*mesh);
    return mesh;
}

}  // namespace obj_loader

namespace scene_loader {

using MeshCache = std::map<std::string, std::shared_ptr<const Mesh>>;

ShapeType parseShapeType(std::string name) {
    std::transform(name.begin(), name.end(), name.begin(),
                   [](unsigned char c) { return std::toupper(c); });

    if (name == "SQUARE")   return ShapeType::Cube;
    if (name == "TRIANGLE") return ShapeType::Pyramid;
    if (name == "CIRCLE")   return ShapeType::Sphere;
    throw std::runtime_error("Tipo de objeto desconhecido: " + name);
}

// Aceita cores em [0,1] ou em [0,255].
Color normalizeColor(Color color) {
    const float maxComponent = std::max({color.r, color.g, color.b, color.a});
    if (maxComponent > 1.0f) {
        color.r /= 255.0f;
        color.g /= 255.0f;
        color.b /= 255.0f;
        color.a /= 255.0f;
    }
    return color;
}

using obj_loader::trim;

// Procura o modelo ao lado do arquivo de cena e, depois, a partir do diretório atual.
std::string resolveModelPath(const std::string& name, const std::filesystem::path& sceneDir) {
    std::error_code ignored;
    const std::filesystem::path besideScene = sceneDir / name;
    if (std::filesystem::exists(besideScene, ignored)) return besideScene.string();
    if (std::filesystem::exists(name, ignored))        return name;
    throw std::runtime_error("Modelo OBJ nao encontrado: \"" + name + "\"");
}

// Interpreta uma linha no formato: $<arquivo.obj>(<x>,<y>,<z>)(<r>,<g>,<b>,<a>)(<s>)
// `start` é a posição logo após o '$'.
SceneObject parseMeshLine(const std::string& line, size_t start,
                          const std::filesystem::path& sceneDir, MeshCache& cache) {
    const size_t open = line.find('(', start);
    const std::string modelName = (open == std::string::npos)
                                      ? std::string() : trim(line.substr(start, open - start));
    if (modelName.empty()) {
        throw std::runtime_error("Linha com formato invalido: \"" + line + "\"");
    }

    SceneObject object;
    Color color;
    const int parsedFields = std::sscanf(
        line.c_str() + open, "(%f,%f,%f)(%f,%f,%f,%f)(%f)",
        &object.position.x, &object.position.y, &object.position.z,
        &color.r, &color.g, &color.b, &color.a,
        &object.scale);

    constexpr int kExpectedFields = 8;
    if (parsedFields != kExpectedFields) {
        throw std::runtime_error("Linha com formato invalido: \"" + line + "\"");
    }

    const std::string resolvedPath = resolveModelPath(modelName, sceneDir);
    auto cached = cache.find(resolvedPath);
    if (cached == cache.end()) {
        cached = cache.emplace(resolvedPath, obj_loader::load(resolvedPath)).first;
    }

    // A cor da linha só é lida para validar o formato: o modelo usa o shading do OBJ/MTL.
    object.type = ShapeType::Mesh;
    object.mesh = cached->second;
    return object;
}

// Interpreta uma linha no formato: <w>(<x>,<y>,<z>)(<r>,<g>,<b>,<a>)(<s>)
// ou, para modelos OBJ: $<arquivo.obj>(<x>,<y>,<z>)(<r>,<g>,<b>,<a>)(<s>)
SceneObject parseLine(const std::string& line, const std::filesystem::path& sceneDir,
                      MeshCache& cache) {
    const size_t firstChar = line.find_first_not_of(" \t");
    if (firstChar != std::string::npos && line[firstChar] == '$') {
        return parseMeshLine(line, firstChar + 1, sceneDir, cache);
    }

    char  typeName[32];
    SceneObject object;
    Color color;

    const int parsedFields = std::sscanf(
        line.c_str(), " %31[A-Za-z](%f,%f,%f)(%f,%f,%f,%f)(%f)",
        typeName,
        &object.position.x, &object.position.y, &object.position.z,
        &color.r, &color.g, &color.b, &color.a,
        &object.scale);

    constexpr int kExpectedFields = 9;
    if (parsedFields != kExpectedFields) {
        throw std::runtime_error("Linha com formato invalido: \"" + line + "\"");
    }

    object.type  = parseShapeType(typeName);
    object.color = normalizeColor(color);
    return object;
}

Scene loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo: " + path);
    }

    std::string line;
    int expectedObjects = 0;
    if (!std::getline(file, line) || std::sscanf(line.c_str(), "%d", &expectedObjects) != 1
        || expectedObjects < 0) {
        throw std::runtime_error("A primeira linha deve conter o numero de objetos (N).");
    }

    const std::filesystem::path sceneDir = std::filesystem::path(path).parent_path();
    MeshCache meshCache;  // o mesmo .obj usado várias vezes é lido uma só vez

    Scene scene;
    scene.reserve(expectedObjects);

    while (static_cast<int>(scene.size()) < expectedObjects && std::getline(file, line)) {
        const bool isBlank = std::all_of(line.begin(), line.end(),
                                         [](unsigned char c) { return std::isspace(c); });
        if (isBlank) continue;
        scene.push_back(parseLine(line, sceneDir, meshCache));
    }

    if (static_cast<int>(scene.size()) != expectedObjects) {
        std::cerr << "Aviso: esperados " << expectedObjects << " objetos, lidos "
                  << scene.size() << ".\n";
    }
    return scene;
}

}  // namespace scene_loader

// ============================================================================
// Câmera: enquadra a cena automaticamente
// ============================================================================

// A câmera orbita o centro da cena (rotação yaw/pitch definida em `config`)
// e olha para ele. O mesmo enquadramento é usado nas duas projeções,
// para facilitar a comparação.
struct CameraFraming {
    Vec3  sceneCenter;
    float sceneRadius = 1.0f;  // raio da esfera que contém toda a cena
    float distance    = 1.0f;  // distância da câmera ao centro
    float nearPlane   = 0.1f;
    float farPlane    = 10.0f;
};

namespace camera {

float toRadians(float degrees) { return degrees * config::kPi / 180.0f; }

// `extraHeightAbove` reserva espaço acima de cada objeto (usado pelos rótulos).
CameraFraming computeFraming(const Scene& scene, float aspectRatio, float extraHeightAbove) {
    CameraFraming framing;

    if (!scene.empty()) {
        Vec3 minCorner = scene.front().position;
        Vec3 maxCorner = scene.front().position;
        for (const SceneObject& object : scene) {
            const float extent = objectExtent(object);
            minCorner.x = std::min(minCorner.x, object.position.x - extent);
            minCorner.y = std::min(minCorner.y, object.position.y - extent);
            minCorner.z = std::min(minCorner.z, object.position.z - extent);
            maxCorner.x = std::max(maxCorner.x, object.position.x + extent);
            maxCorner.y = std::max(maxCorner.y, object.position.y + extent + extraHeightAbove);
            maxCorner.z = std::max(maxCorner.z, object.position.z + extent);
        }
        framing.sceneCenter = {(minCorner.x + maxCorner.x) * 0.5f,
                               (minCorner.y + maxCorner.y) * 0.5f,
                               (minCorner.z + maxCorner.z) * 0.5f};

        float radius = 0.0f;
        for (const SceneObject& object : scene) {
            const float distanceToCenter =
                vec::length(vec::subtract(object.position, framing.sceneCenter));
            radius = std::max(radius, distanceToCenter + objectExtent(object) + extraHeightAbove);
        }
        framing.sceneRadius = std::max(radius, 1e-3f) * config::kFramingMargin;
    }

    // Distância para que a esfera da cena caiba no FOV vertical e horizontal.
    const float halfFovVertical   = toRadians(config::kFieldOfViewDeg) * 0.5f;
    const float halfFovHorizontal = std::atan(std::tan(halfFovVertical) * aspectRatio);
    const float limitingHalfFov   = std::min(halfFovVertical, halfFovHorizontal);

    framing.distance  = framing.sceneRadius / std::sin(limitingHalfFov);
    framing.nearPlane = framing.distance * 0.1f;
    framing.farPlane  = framing.distance + framing.sceneRadius * 2.0f;
    return framing;
}

// Define a matriz de projeção e deixa a matriz de modelo/visão como identidade.
void applyProjection(ProjectionType projection, const CameraFraming& framing, float aspectRatio) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    if (projection == ProjectionType::Perspective) {
        const float top   = framing.nearPlane * std::tan(toRadians(config::kFieldOfViewDeg) * 0.5f);
        const float right = top * aspectRatio;
        glFrustum(-right, right, -top, top, framing.nearPlane, framing.farPlane);
    } else {
        // A menor dimensão da janela cobre exatamente o diâmetro da cena.
        const float halfHeight = (aspectRatio >= 1.0f) ? framing.sceneRadius
                                                       : framing.sceneRadius / aspectRatio;
        const float halfWidth  = halfHeight * aspectRatio;
        glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight,
                framing.nearPlane, framing.farPlane);
    }

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Posiciona a câmera: afasta, inclina, gira e centraliza a cena.
// Deve ser chamada depois de `applyProjection` (e da luz, que fica fixa na câmera).
void applyView(const CameraFraming& framing) {
    glTranslatef(0.0f, 0.0f, -framing.distance);
    glRotatef(config::kCameraPitchDeg, 1.0f, 0.0f, 0.0f);
    glRotatef(config::kCameraYawDeg,   0.0f, 1.0f, 0.0f);
    glTranslatef(-framing.sceneCenter.x, -framing.sceneCenter.y, -framing.sceneCenter.z);
}

// Profundidade de um ponto no espaço da câmera (menor = mais distante).
// Usada para ordenar objetos translúcidos do fundo para a frente.
float viewDepth(const Vec3& worldPoint, const CameraFraming& framing) {
    const float yaw   = toRadians(config::kCameraYawDeg);
    const float pitch = toRadians(config::kCameraPitchDeg);

    const Vec3 offset = vec::subtract(worldPoint, framing.sceneCenter);
    const float zAfterYaw = -offset.x * std::sin(yaw) + offset.z * std::cos(yaw);
    return offset.y * std::sin(pitch) + zAfterYaw * std::cos(pitch);
}

}  // namespace camera

// ============================================================================
// Iluminação (pipeline fixo)
// ============================================================================

namespace lighting {

// Configuração feita uma única vez.
void configure() {
    const float ambient[4]  = {config::kLightAmbient, config::kLightAmbient,
                               config::kLightAmbient, 1.0f};
    const float diffuse[4]  = {config::kLightDiffuse, config::kLightDiffuse,
                               config::kLightDiffuse, 1.0f};
    const float noLight[4]  = {0.0f, 0.0f, 0.0f, 1.0f};

    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, noLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);  // faces de trás também recebem luz

    // A cor do objeto (glColor) vira o material, inclusive o alpha.
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
}

// A posição da luz é transformada pela matriz atual: chamar com a matriz identidade
// mantém a luz fixa em relação à câmera.
void placeLight() { glLightfv(GL_LIGHT0, GL_POSITION, config::kLightDirection); }

}  // namespace lighting

// ============================================================================
// Geometria das formas 3D (centradas na origem, tamanho 1)
// ============================================================================

namespace shapes {

using Polygon = std::vector<Vec3>;  // vértices em sentido anti-horário visto de fora

// Desenha uma face plana; a normal é calculada a partir dos três primeiros vértices.
void drawPolygon(const Polygon& polygon) {
    const Vec3 normal = vec::normalize(vec::cross(vec::subtract(polygon[1], polygon[0]),
                                                  vec::subtract(polygon[2], polygon[1])));
    glNormal3f(normal.x, normal.y, normal.z);

    glBegin(GL_POLYGON);
    for (const Vec3& vertex : polygon) glVertex3f(vertex.x, vertex.y, vertex.z);
    glEnd();
}

void drawPolygons(const std::vector<Polygon>& polygons) {
    for (const Polygon& polygon : polygons) drawPolygon(polygon);
}

// Cubo de aresta 1.
std::vector<Polygon> buildCubeFaces() {
    return {
        {{-0.5f, -0.5f,  0.5f}, { 0.5f, -0.5f,  0.5f}, { 0.5f,  0.5f,  0.5f}, {-0.5f,  0.5f,  0.5f}},  // +Z
        {{ 0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f,  0.5f, -0.5f}, { 0.5f,  0.5f, -0.5f}},  // -Z
        {{ 0.5f, -0.5f,  0.5f}, { 0.5f, -0.5f, -0.5f}, { 0.5f,  0.5f, -0.5f}, { 0.5f,  0.5f,  0.5f}},  // +X
        {{-0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f,  0.5f}, {-0.5f,  0.5f,  0.5f}, {-0.5f,  0.5f, -0.5f}},  // -X
        {{-0.5f,  0.5f,  0.5f}, { 0.5f,  0.5f,  0.5f}, { 0.5f,  0.5f, -0.5f}, {-0.5f,  0.5f, -0.5f}},  // +Y
        {{-0.5f, -0.5f, -0.5f}, { 0.5f, -0.5f, -0.5f}, { 0.5f, -0.5f,  0.5f}, {-0.5f, -0.5f,  0.5f}},  // -Y
    };
}

// Pirâmide de base quadrada (lado 1) e altura 1: base em y = -0.5, ápice em y = +0.5.
std::vector<Polygon> buildPyramidFaces() {
    const Vec3 frontLeft  {-0.5f, -0.5f,  0.5f};
    const Vec3 frontRight { 0.5f, -0.5f,  0.5f};
    const Vec3 backRight  { 0.5f, -0.5f, -0.5f};
    const Vec3 backLeft   {-0.5f, -0.5f, -0.5f};
    const Vec3 apex       { 0.0f,  0.5f,  0.0f};

    return {
        {backLeft, backRight, frontRight, frontLeft},  // base
        {frontLeft, frontRight, apex},                 // face frontal
        {frontRight, backRight, apex},                 // face direita
        {backRight, backLeft, apex},                   // face traseira
        {backLeft, frontLeft, apex},                   // face esquerda
    };
}

const std::vector<Polygon> kCubeFaces    = buildCubeFaces();
const std::vector<Polygon> kPyramidFaces = buildPyramidFaces();

// Ponto da esfera de diâmetro 1; a normal é a direção a partir do centro.
void emitSpherePoint(float polarAngle, float azimuth) {
    constexpr float kRadius = 0.5f;
    const Vec3 normal{std::sin(polarAngle) * std::cos(azimuth),
                      std::cos(polarAngle),
                      std::sin(polarAngle) * std::sin(azimuth)};
    glNormal3f(normal.x, normal.y, normal.z);
    glVertex3f(kRadius * normal.x, kRadius * normal.y, kRadius * normal.z);
}

// Esfera de diâmetro 1, feita de faixas de triângulos entre paralelos consecutivos.
void drawSphere() {
    for (int stack = 0; stack < config::kSphereStacks; ++stack) {
        const float upperAngle = config::kPi * stack       / config::kSphereStacks;
        const float lowerAngle = config::kPi * (stack + 1) / config::kSphereStacks;

        glBegin(GL_TRIANGLE_STRIP);
        for (int slice = 0; slice <= config::kSphereSlices; ++slice) {
            const float azimuth = 2.0f * config::kPi * slice / config::kSphereSlices;
            emitSpherePoint(lowerAngle, azimuth);
            emitSpherePoint(upperAngle, azimuth);
        }
        glEnd();
    }
}

// Malha vinda de um OBJ (triângulos), via vertex arrays, um trecho por material.
void drawMesh(const Mesh& mesh) {
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, mesh.positions.data());
    glNormalPointer(GL_FLOAT, 0, mesh.normals.data());

    for (const MeshPart& part : mesh.parts) {
        const Material& material = part.material;
        const float specular[4] = {material.specular[0], material.specular[1],
                                   material.specular[2], 1.0f};
        glColor4f(material.diffuse.r, material.diffuse.g, material.diffuse.b, material.diffuse.a);
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, material.shininess);
        glDrawArrays(GL_TRIANGLES, static_cast<GLint>(part.firstVertex),
                     static_cast<GLsizei>(part.vertexCount));
    }

    // Restaura o material padrão (sem brilho) para os primitivos.
    const float noSpecular[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, noSpecular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.0f);

    glDisableClientState(GL_NORMAL_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);
}

void draw(ShapeType type) {
    switch (type) {
        case ShapeType::Mesh:    break;  // desenhado por drawMesh (precisa dos dados da malha)
        case ShapeType::Cube:    drawPolygons(kCubeFaces);    break;
        case ShapeType::Pyramid: drawPolygons(kPyramidFaces); break;
        case ShapeType::Sphere:  drawSphere();                break;
    }
}

}  // namespace shapes

void drawObject(const SceneObject& object) {
    glPushMatrix();
    glTranslatef(object.position.x, object.position.y, object.position.z);
    glScalef(object.scale, object.scale, object.scale);
    glColor4f(object.color.r, object.color.g, object.color.b, object.color.a);
    if (object.type == ShapeType::Mesh && object.mesh) {
        // Modelos OBJ podem ter malhas abertas ou com orientação de faces inconsistente:
        // sem descarte de faces, nada some. A luz já é de dois lados.
        glDisable(GL_CULL_FACE);
        shapes::drawMesh(*object.mesh);
        glEnable(GL_CULL_FACE);
    } else {
        shapes::draw(object.type);
    }
    glPopMatrix();
}

// ============================================================================
// Rótulos: uma letra (A-Z) branca acima de cada objeto
// ============================================================================

namespace labels {

constexpr int   kLetterCount = 26;
constexpr float kGlyphWidth  = 2.0f;  // largura da letra na grade da fonte
constexpr float kGlyphHeight = 4.0f;  // altura da letra na grade da fonte

struct Layout {
    float height;  // altura da letra, em unidades do mundo
    float gap;     // espaço entre o objeto e a base da letra
};

using Stroke = std::vector<std::pair<float, float>>;  // sequência de pontos ligados
using Glyph  = std::vector<Stroke>;                   // conjunto de traços de uma letra

// Fonte vetorial em uma grade de 2 x 4. Traços separados por '|',
// pontos "x,y" separados por espaço (cada traço é uma linha poligonal).
const char* const kGlyphDefinitions[kLetterCount] = {
    /* A */ "0,0 1,4 2,0|0.5,1.6 1.5,1.6",
    /* B */ "0,0 0,4 1.4,4 2,3.4 2,2.6 1.4,2 0,2|1.4,2 2,1.4 2,0.6 1.4,0 0,0",
    /* C */ "2,3.4 1.4,4 0.6,4 0,3.4 0,0.6 0.6,0 1.4,0 2,0.6",
    /* D */ "0,0 0,4 1.2,4 2,3.2 2,0.8 1.2,0 0,0",
    /* E */ "2,4 0,4 0,0 2,0|0,2 1.5,2",
    /* F */ "2,4 0,4 0,0|0,2 1.5,2",
    /* G */ "2,3.4 1.4,4 0.6,4 0,3.4 0,0.6 0.6,0 1.4,0 2,0.6 2,2 1,2",
    /* H */ "0,0 0,4|2,0 2,4|0,2 2,2",
    /* I */ "0.3,4 1.7,4|1,4 1,0|0.3,0 1.7,0",
    /* J */ "0,0.8 0.6,0 1.4,0 2,0.6 2,4",
    /* K */ "0,0 0,4|2,4 0,2 2,0",
    /* L */ "0,4 0,0 2,0",
    /* M */ "0,0 0,4 1,2 2,4 2,0",
    /* N */ "0,0 0,4 2,0 2,4",
    /* O */ "0.6,0 0,0.6 0,3.4 0.6,4 1.4,4 2,3.4 2,0.6 1.4,0 0.6,0",
    /* P */ "0,0 0,4 1.4,4 2,3.4 2,2.6 1.4,2 0,2",
    /* Q */ "0.6,0 0,0.6 0,3.4 0.6,4 1.4,4 2,3.4 2,0.6 1.4,0 0.6,0|1.1,1 2,0",
    /* R */ "0,0 0,4 1.4,4 2,3.4 2,2.6 1.4,2 0,2|0.9,2 2,0",
    /* S */ "2,3.4 1.4,4 0.6,4 0,3.4 0,2.6 0.6,2 1.4,2 2,1.4 2,0.6 1.4,0 0.6,0 0,0.6",
    /* T */ "0,4 2,4|1,4 1,0",
    /* U */ "0,4 0,0.6 0.6,0 1.4,0 2,0.6 2,4",
    /* V */ "0,4 1,0 2,4",
    /* W */ "0,4 0.5,0 1,2.5 1.5,0 2,4",
    /* X */ "0,0 2,4|0,4 2,0",
    /* Y */ "0,4 1,2 2,4|1,2 1,0",
    /* Z */ "0,4 2,4 0,0 2,0",
};

Glyph parseGlyph(const std::string& definition) {
    Glyph glyph;
    std::istringstream strokeStream(definition);
    std::string strokeText;

    while (std::getline(strokeStream, strokeText, '|')) {
        Stroke stroke;
        std::istringstream pointStream(strokeText);
        std::string pointText;
        while (pointStream >> pointText) {
            float x = 0.0f, y = 0.0f;
            if (std::sscanf(pointText.c_str(), "%f,%f", &x, &y) == 2) {
                stroke.emplace_back(x, y);
            }
        }
        glyph.push_back(std::move(stroke));
    }
    return glyph;
}

// Letras já convertidas (criadas uma única vez).
const Glyph& glyphFor(char letter) {
    static const std::vector<Glyph> glyphs = [] {
        std::vector<Glyph> parsed;
        for (const char* definition : kGlyphDefinitions) parsed.push_back(parseGlyph(definition));
        return parsed;
    }();
    return glyphs[letter - 'A'];
}

// A, B, ..., Z e, se houver mais de 26 objetos, recomeça no A.
char letterForIndex(size_t objectIndex) {
    return static_cast<char>('A' + objectIndex % kLetterCount);
}

Layout computeLayout(float sceneRadius) {
    const float height = config::kLabelHeightRatio * sceneRadius;
    return {height, height * config::kLabelGapRatio};
}

void drawStrokes(const Glyph& glyph, float widthInPixels) {
    glLineWidth(widthInPixels);
    glPointSize(widthInPixels);  // pontos nos vértices arredondam as junções

    for (const Stroke& stroke : glyph) {
        glBegin(GL_LINE_STRIP);
        for (const auto& [x, y] : stroke) glVertex2f(x, y);
        glEnd();

        glBegin(GL_POINTS);
        for (const auto& [x, y] : stroke) glVertex2f(x, y);
        glEnd();
    }
}

// Letra centralizada sobre o objeto. Fica acima da esfera que envolve o objeto,
// então nunca encosta nele, qualquer que seja o ângulo da câmera.
// A letra é "billboard": desfaz a rotação da câmera para ficar sempre de frente e legível.
void drawLabel(size_t objectIndex, const SceneObject& object, const Layout& layout) {
    const Glyph& glyph = glyphFor(letterForIndex(objectIndex));
    const float baseHeight = object.position.y + objectExtent(object) + layout.gap;
    const float unitSize   = layout.height / kGlyphHeight;

    glPushMatrix();
    glTranslatef(object.position.x, baseHeight, object.position.z);
    glRotatef(-config::kCameraYawDeg,   0.0f, 1.0f, 0.0f);
    glRotatef(-config::kCameraPitchDeg, 1.0f, 0.0f, 0.0f);
    glScalef(unitSize, unitSize, 1.0f);

    float height = 0.0f;
    if(object.type == ShapeType::Sphere) {
        height = 5.0f; // - (0.2f * object.position.z);  // altura da esfera
    }
    glTranslatef(-kGlyphWidth * 0.5f,  height, 0.0f);


    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);  // contorno preto: mantém a letra legível sobre cores claras
    drawStrokes(glyph, config::kLabelOutlinePx);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);  // letra branca
    drawStrokes(glyph, config::kLabelStrokePx);
    glPopMatrix();
}

}  // namespace labels

// ============================================================================
// Desenho da cena
// ============================================================================

namespace {

bool isOpaque(const SceneObject& object) {
    if (object.type == ShapeType::Mesh && object.mesh) return !object.mesh->translucent;
    return object.color.a >= config::kOpaqueAlphaThreshold;
}

// Objetos opacos: o teste de profundidade resolve a oclusão, em qualquer ordem.
void drawOpaqueObjects(const std::vector<const SceneObject*>& objects) {
    glCullFace(GL_BACK);
    for (const SceneObject* object : objects) drawObject(*object);
}

// Objetos translúcidos: do mais distante para o mais próximo, sem escrever profundidade.
// Cada objeto é desenhado em duas passadas (faces de trás e depois faces da frente),
// o que mostra corretamente o interior de formas convexas semitransparentes.
void drawTranslucentObjects(std::vector<const SceneObject*> objects,
                            const CameraFraming& framing) {
    std::sort(objects.begin(), objects.end(),
              [&framing](const SceneObject* a, const SceneObject* b) {
                  return camera::viewDepth(a->position, framing) <
                         camera::viewDepth(b->position, framing);
              });

    glDepthMask(GL_FALSE);
    for (const SceneObject* object : objects) {
        if (object->type == ShapeType::Mesh) {  // sem culling: uma única passada
            drawObject(*object);
            continue;
        }
        glCullFace(GL_FRONT);  // desenha só as faces de trás
        drawObject(*object);
        glCullFace(GL_BACK);   // desenha só as faces da frente
        drawObject(*object);
    }
    glDepthMask(GL_TRUE);
}

void drawSolids(const Scene& scene, const CameraFraming& framing) {
    std::vector<const SceneObject*> opaqueObjects;
    std::vector<const SceneObject*> translucentObjects;
    for (const SceneObject& object : scene) {
        (isOpaque(object) ? opaqueObjects : translucentObjects).push_back(&object);
    }

    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);

    drawOpaqueObjects(opaqueObjects);
    drawTranslucentObjects(translucentObjects, framing);

    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
}

// Rótulos: sem luz e sem teste de profundidade, para ficarem sempre por cima.
void drawLabels(const Scene& scene, const labels::Layout& labelLayout) {
    for (size_t index = 0; index < scene.size(); ++index) {
        labels::drawLabel(index, scene[index], labelLayout);
    }
}

}  // namespace

void drawScene(const Scene& scene, const labels::Layout& labelLayout,
               const CameraFraming& framing) {
    drawSolids(scene, framing);
    drawLabels(scene, labelLayout);
}

// ============================================================================
// Contexto OpenGL offscreen (janela oculta + framebuffer object)
// ============================================================================

class OffscreenRenderer {
public:
    OffscreenRenderer(int width, int height) : width_(width), height_(height) {
        createContext();
        createFramebuffer();
        configureRenderState();
    }

    ~OffscreenRenderer() {
        glDeleteFramebuffers(1, &framebuffer_);
        glDeleteRenderbuffers(1, &colorBuffer_);
        glDeleteRenderbuffers(1, &depthBuffer_);
        if (window_) glfwDestroyWindow(window_);
        glfwTerminate();
    }

    OffscreenRenderer(const OffscreenRenderer&) = delete;
    OffscreenRenderer& operator=(const OffscreenRenderer&) = delete;

    void render(const Scene& scene, ProjectionType projection, const std::string& outputPath) {
        const float aspectRatio = static_cast<float>(width_) / static_cast<float>(height_);

        // O tamanho dos rótulos depende do tamanho da cena; depois a câmera
        // é enquadrada reservando espaço para eles acima dos objetos.
        const float sceneRadius = camera::computeFraming(scene, aspectRatio, 0.0f).sceneRadius;
        const labels::Layout labelLayout = labels::computeLayout(sceneRadius);
        const CameraFraming framing = camera::computeFraming(
            scene, aspectRatio, labelLayout.gap + labelLayout.height);

        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
        glViewport(0, 0, width_, height_);
        glDepthMask(GL_TRUE);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        if(config::kDrawGrid) {
            drawGrid();
        }
        camera::applyProjection(projection, framing, aspectRatio);
        lighting::placeLight();       // com a matriz identidade: luz fixa na câmera
        camera::applyView(framing);
        drawScene(scene, labelLayout, framing);
        glFinish();

        saveFramebufferAsJpg(outputPath);
    }

private:
    void createContext() {
        if (!glfwInit()) throw std::runtime_error("Falha ao inicializar o GLFW.");

        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        window_ = glfwCreateWindow(width_, height_, "offscreen", nullptr, nullptr);
        if (!window_) throw std::runtime_error("Falha ao criar o contexto OpenGL.");
        glfwMakeContextCurrent(window_);

        glewExperimental = GL_TRUE;
        if (glewInit() != GLEW_OK) throw std::runtime_error("Falha ao inicializar o GLEW.");
    }

    void createFramebuffer() {
        glGenRenderbuffers(1, &colorBuffer_);
        glBindRenderbuffer(GL_RENDERBUFFER, colorBuffer_);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, width_, height_);

        glGenRenderbuffers(1, &depthBuffer_);
        glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer_);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width_, height_);

        glGenFramebuffers(1, &framebuffer_);
        glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                                  GL_RENDERBUFFER, colorBuffer_);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                                  GL_RENDERBUFFER, depthBuffer_);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            throw std::runtime_error("Framebuffer offscreen incompleto.");
        }
    }

    static void configureRenderState() {
        const float shade = config::kBackgroundShade;
        glClearColor(shade, shade, shade, 1.0f);  // fundo escuro: letras brancas legíveis
        glDepthFunc(GL_LEQUAL);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glEnable(GL_LINE_SMOOTH);                 // traços das letras sem serrilhado
        glEnable(GL_POINT_SMOOTH);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
        glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

        lighting::configure();
    }

    void saveFramebufferAsJpg(const std::string& outputPath) const {
        constexpr int kChannels = 3;
        std::vector<unsigned char> pixels(static_cast<size_t>(width_) * height_ * kChannels);

        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(0, 0, width_, height_, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

        // O OpenGL entrega a imagem de baixo para cima.
        stbi_flip_vertically_on_write(1);
        const int ok = stbi_write_jpg(outputPath.c_str(), width_, height_, kChannels,
                                      pixels.data(), config::kJpgQuality);
        if (!ok) throw std::runtime_error("Falha ao gravar a imagem: " + outputPath);

        std::cout << "Imagem gerada: " << outputPath << "\n";
    }

    int          width_;
    int          height_;
    GLFWwindow*  window_      = nullptr;
    GLuint       framebuffer_ = 0;
    GLuint       colorBuffer_ = 0;
    GLuint       depthBuffer_ = 0;
};


int contains(const std::vector<std::string_view>& args, std::string_view value) {
    for (int i = 0; i < static_cast<int>(args.size()); i++) {
        if (args[i].find(value) != std::string_view::npos) {
            return i;
        }
    }

    return 0;
}

void initializeParams(int argc, char* argv[]) {
    std::vector<std::string_view> sliced;
    if (argc <= 2) return;

    sliced.reserve(static_cast<size_t>(argc - 2));
    for (int i = 2; i < argc; ++i) {
        sliced.emplace_back(argv[i]);
    }
    
    if(contains(sliced, "--grid")) {
        config::kDrawGrid = true;
    }


    int index = contains(sliced, "--prefix=");
    if(index>=0) {
        config::kCurrentIndex = std::string(sliced[index]).substr(9);
    }
}


// ============================================================================
// main
// ============================================================================

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0] << " <arquivo_de_cena.txt> <opts>\n";
        return EXIT_FAILURE;
    }
    initializeParams(argc, argv);

    try {
        const Scene scene = scene_loader::loadFromFile(argv[1]);
        if (scene.size() > static_cast<size_t>(labels::kLetterCount)) {
            std::cerr << "Aviso: mais de " << labels::kLetterCount
                      << " objetos; as letras recomecam no A apos o Z.\n";
        }

        OffscreenRenderer renderer(config::kImageWidth, config::kImageHeight);

        std::string perspectiveOutput =config::kCurrentIndex + config::kOutputPerspective;
        std::string orthographicOutput =config::kCurrentIndex + config::kOutputOrthographic;

        renderer.render(scene, ProjectionType::Perspective,  perspectiveOutput);
        renderer.render(scene, ProjectionType::Orthographic, orthographicOutput);
    } catch (const std::exception& error) {
        std::cerr << "Erro: " << error.what() << "\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}