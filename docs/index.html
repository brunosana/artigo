<!DOCTYPE html>
<html lang="pt-BR" class="dark">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Estudo de Percepção Espacial | Coleta de Amostras CG</title>
    <script src="https://cdn.tailwindcss.com"></script>
    <link rel="preconnect" href="https://fonts.googleapis.com">
    <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;500;600;700&family=JetBrains+Mono:wght@400;500;600&display=swap" rel="stylesheet">
    <script>
        tailwind.config = {
            darkMode: 'class',
            theme: {
                extend: {
                    fontFamily: {
                        sans: ['Inter', 'sans-serif'],
                        mono: ['JetBrains Mono', 'monospace'],
                    },
                    colors: {
                        neutralLab: {
                            950: '#121215',
                            900: '#18181C',
                            850: '#1E1E24', // Fundo calibrado neutro
                            800: '#27272F',
                            700: '#363640',
                            400: '#9CA3AF',
                            200: '#E5E7EB',
                        }
                    }
                }
            }
        }
    </script>
    <style>
        /* Ajustes finos de ergonomia visual e ausência de distrações */
        body {
            background-color: #18181C;
            color: #E5E7EB;
            -webkit-font-smoothing: antialiased;
            -moz-osx-font-smoothing: grayscale;
        }
        .light-mode body {
            background-color: #F4F4F6;
            color: #18181C;
        }
        /* Transição suave para estímulos visuais */
        .stimulus-fade {
            animation: stimulusAppear 0.22s cubic-bezier(0.16, 1, 0.3, 1) forwards;
        }
        @keyframes stimulusAppear {
            from { opacity: 0; transform: scale(0.992); }
            to { opacity: 1; transform: scale(1); }
        }
        /* Custom scrollbar discreta */
        ::-webkit-scrollbar {
            width: 6px;
            height: 6px;
        }
        ::-webkit-scrollbar-track {
            background: transparent;
        }
        ::-webkit-scrollbar-thumb {
            background: #363640;
            border-radius: 9999px;
        }
    </style>
</head>
<body class="min-h-screen flex flex-col justify-between transition-colors duration-200 selection:bg-indigo-500/30 selection:text-indigo-200">

    <!-- Barra de Progresso Superior Minimalista (Ativa apenas durante o experimento) -->
    <div id="top-progress-container" class="fixed top-0 left-0 right-0 h-1.5 bg-neutralLab-800 z-50 hidden">
        <div id="top-progress-bar" class="h-full bg-indigo-500 transition-all duration-300 ease-out" style="width: 0%"></div>
    </div>

    <!-- Cabeçalho Técnico Minimalista -->
    <header class="w-full max-w-5xl mx-auto px-4 sm:px-6 pt-5 pb-3 flex items-center justify-between text-xs text-neutral-400">
        <div class="flex items-center gap-2.5">
            <span class="w-2 h-2 rounded-full bg-emerald-500 animate-pulse"></span>
            <span class="font-mono tracking-wider uppercase text-[11px] font-medium">LAB-CG • V2.4</span>
        </div>

        <div class="flex items-center gap-3">
            <!-- Toggle Modo Pesquisador (Telemetria em Tempo Real) -->
            <!-- <button id="toggle-researcher-btn" type="button" onclick="toggleResearcherMode()"
                class="flex items-center gap-2 px-3 py-1.5 rounded-lg border border-neutral-700/80 bg-neutralLab-850/80 hover:bg-neutralLab-800 text-neutral-300 transition-all cursor-pointer"
                title="Exibir telemetria de cronometragem em tempo real">
                <svg class="w-3.5 h-3.5 text-indigo-400" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                    <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M9 19v-6a2 2 0 00-2-2H5a2 2 0 00-2 2v6a2 2 0 002 2h2a2 2 0 002-2zm0 0V9a2 2 0 012-2h2a2 2 0 012 2v10m-6 0a2 2 0 002 2h2a2 2 0 002-2m0 0V5a2 2 0 012-2h2a2 2 0 012 2v14a2 2 0 01-2 2h-2a2 2 0 01-2-2z"></path>
                </svg>
                <span>Modo Pesquisador: <strong id="researcher-status-label" class="text-indigo-400">OFF</strong></span>
            </button> -->

            <!-- Toggle Calibração de Luminância (Escuro Neutro / Claro Neutro) -->
            <button id="toggle-theme-btn" type="button" onclick="toggleCalibrationTheme()"
                class="p-1.5 rounded-lg border border-neutral-700/80 bg-neutralLab-850/80 hover:bg-neutralLab-800 text-neutral-300 transition-all cursor-pointer"
                title="Alternar luminância do ambiente (Cinza Neutro Escuro / Claro)">
                <svg id="theme-icon-sun" class="w-4 h-4 hidden" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                    <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M12 3v1m0 16v1m9-9h-1M4 12H3m15.364 6.364l-.707-.707M6.343 6.343l-.707-.707m12.728 0l-.707.707M6.343 17.657l-.707.707M16 12a4 4 0 11-8 0 4 4 0 018 0z"></path>
                </svg>
                <svg id="theme-icon-moon" class="w-4 h-4" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                    <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M20.354 15.354A9 9 0 018.646 3.646 9.003 9.003 0 0012 21a9.003 9.003 0 008.354-5.646z"></path>
                </svg>
            </button>
        </div>
    </header>

    <!-- Painel Flutuante de Telemetria do Pesquisador -->
    <div id="researcher-hud" class="hidden fixed bottom-4 right-4 z-40 bg-neutralLab-900/95 backdrop-blur-md border border-indigo-500/40 rounded-xl p-3.5 shadow-2xl font-mono text-xs w-64 text-neutral-200">
        <div class="flex items-center justify-between border-b border-neutral-800 pb-2 mb-2">
            <span class="text-indigo-400 font-semibold uppercase tracking-wider text-[10px]">Telemetria Psicofísica</span>
            <span class="px-1.5 py-0.5 rounded bg-indigo-500/20 text-indigo-300 text-[10px]">60Hz+ Sync</span>
        </div>
        <div class="space-y-1.5">
            <div class="flex justify-between">
                <span class="text-neutral-400">Estado:</span>
                <span id="hud-state" class="text-emerald-400">Aguardando Início</span>
            </div>
            <div class="flex justify-between">
                <span class="text-neutral-400">Estímulo Atual:</span>
                <span id="hud-stimulus">-</span>
            </div>
            <div class="flex justify-between">
                <span class="text-neutral-400">Tempo Decorrido:</span>
                <span id="hud-live-timer" class="text-amber-400 font-semibold">0 ms</span>
            </div>
            <div class="flex justify-between">
                <span class="text-neutral-400">Última Escolha:</span>
                <span id="hud-last-rt" class="text-neutral-200">-</span>
            </div>
        </div>
    </div>

    <!-- Container Principal Centralizado -->
    <main class="flex-grow flex items-center justify-center px-4 sm:px-6 py-4">

        <!-- ===================================================================== -->
        <!-- ETAPA 1: TELA DE BOAS-VINDAS E DADOS DEMOGRÁFICOS                     -->
        <!-- ===================================================================== -->
        <section id="screen-demographics" class="w-full max-w-xl bg-neutralLab-850 border border-neutral-800 rounded-2xl p-6 sm:p-8 shadow-2xl transition-all">
            <div class="mb-6">
                <span class="inline-block px-2.5 py-1 rounded-md bg-indigo-500/15 text-indigo-400 font-mono text-xs font-medium mb-3">
                    Coleta Experimental • Percepção Visual
                </span>
                <h1 class="text-2xl sm:text-3xl font-bold tracking-tight text-white mb-2.5">
                    Estudo de Percepção Espacial em Computação Gráfica
                </h1>
                <p class="text-sm text-neutral-400 leading-relaxed">
                    Você visualizará uma sequência de <strong class="text-neutral-200"><span id="scene-count">10</span> cenas renderizadas</strong> contendo dois objetos rotulados como <strong class="text-amber-400">A</strong> e <strong class="text-cyan-400">B</strong>. Observe cada imagem com atenção e indique qual objeto aparenta estar mais distante do observador. Responda com naturalidade.
                </p>
            </div>

            <form id="demographics-form" class="space-y-5" novalidate>
                <!-- Campo: Nome -->
                <div>
                    <label for="participant-name" class="block text-xs font-semibold uppercase tracking-wider text-neutral-300 mb-2">
                        Nome Completo<span class="text-rose-400">*</span>
                    </label>
                    <input type="text" id="participant-name" name="name" required autocomplete="off"
                        placeholder="Ex: Ana Silva"
                        class="w-full px-4 py-3 rounded-xl bg-neutralLab-900 border border-neutral-700 text-white placeholder-neutral-500 text-sm focus:outline-none focus:border-indigo-500 focus:ring-2 focus:ring-indigo-500/20 transition-all">
                </div>

                <!-- Campo: Faixa Etária (Radio Cards / Lista de Intervalos) -->
                <div>
                    <label class="block text-xs font-semibold uppercase tracking-wider text-neutral-300 mb-2">
                        Faixa Etária <span class="text-rose-400">*</span>
                    </label>
                    <div class="grid grid-cols-1 sm:grid-cols-2 gap-2.5" role="radiogroup" aria-label="Faixa Etária">
                        <label class="cursor-pointer">
                            <input type="radio" name="age_group" value="Menor de idade (< 18 anos)" class="peer sr-only" required>
                            <div class="px-3.5 py-3 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all flex items-center justify-between">
                                <span>Menor de idade</span>
                                <span class="text-xs font-mono text-neutral-400">&lt; 18 anos</span>
                            </div>
                        </label>
                        <label class="cursor-pointer">
                            <input type="radio" name="age_group" value="Jovem Adulto (18 - 29 anos)" class="peer sr-only">
                            <div class="px-3.5 py-3 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all flex items-center justify-between">
                                <span>Jovem Adulto</span>
                                <span class="text-xs font-mono text-neutral-400">18 – 29</span>
                            </div>
                        </label>
                        <label class="cursor-pointer">
                            <input type="radio" name="age_group" value="Adulto (30 - 59 anos)" class="peer sr-only">
                            <div class="px-3.5 py-3 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all flex items-center justify-between">
                                <span>Adulto</span>
                                <span class="text-xs font-mono text-neutral-400">30 – 59</span>
                            </div>
                        </label>
                        <label class="cursor-pointer">
                            <input type="radio" name="age_group" value="Idoso (60+ anos)" class="peer sr-only">
                            <div class="px-3.5 py-3 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all flex items-center justify-between">
                                <span>Pós Adulto</span>
                                <span class="text-xs font-mono text-neutral-400">60+ anos</span>
                            </div>
                        </label>
                    </div>
                </div>

                <!-- Campo: Sexo -->
                <div>
                    <label class="block text-xs font-semibold uppercase tracking-wider text-neutral-300 mb-2">
                        Sexo <span class="text-rose-400">*</span>
                    </label>
                    <div class="grid grid-cols-1 sm:grid-cols-3 gap-2.5" role="radiogroup" aria-label="Sexo">
                        <label class="cursor-pointer">
                            <input type="radio" name="gender" value="Masculino" class="peer sr-only" required>
                            <div class="px-3.5 py-2.5 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-center text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all">
                                Masculino
                            </div>
                        </label>
                        <label class="cursor-pointer">
                            <input type="radio" name="gender" value="Feminino" class="peer sr-only">
                            <div class="px-3.5 py-2.5 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-center text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all">
                                Feminino
                            </div>
                        </label>
                        <label class="cursor-pointer">
                            <input type="radio" name="gender" value="Outro / Prefiro não informar" class="peer sr-only">
                            <div class="px-3.5 py-2.5 rounded-xl bg-neutralLab-900 border border-neutral-700/90 text-sm text-center text-neutral-300 peer-checked:border-indigo-500 peer-checked:bg-indigo-500/10 peer-checked:text-white hover:border-neutral-600 transition-all">
                                Outro / N/D
                            </div>
                        </label>
                    </div>
                </div>

                <!-- Botão de Início (Habilitado apenas quando válido) -->
                <div class="pt-3">
                    <button type="submit" id="start-experiment-btn" disabled
                        class="w-full py-3.5 px-6 rounded-xl font-semibold text-sm transition-all flex items-center justify-center gap-2
                        bg-neutral-800 text-neutral-500 cursor-not-allowed
                        enabled:bg-indigo-600 enabled:hover:bg-indigo-500 enabled:text-white enabled:shadow-lg enabled:shadow-indigo-600/25 enabled:cursor-pointer">
                        <span>Iniciar Experimento</span>
                        <svg class="w-4 h-4" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M14 5l7 7m0 0l-7 7m7-7H3"></path>
                        </svg>
                    </button>
                    <p id="form-helper-text" class="text-center text-xs text-neutral-500 mt-2.5">
                        Preencha todos os campos obrigatórios para liberar o teste.
                    </p>
                </div>
            </form>
        </section>

        <!-- ===================================================================== -->
        <!-- ETAPA 2: TELA DO EXPERIMENTO (SEQUÊNCIA DE N PERGUNTAS)               -->
        <!-- ===================================================================== -->
        <section id="screen-experiment" class="hidden w-full max-w-3xl flex flex-col items-center">
            <!-- Cabeçalho da Amostra -->
            <div class="w-full flex items-center justify-between mb-3 px-1">
                <div class="flex items-center gap-2">
                    <span id="sample-counter" class="text-xs font-mono font-semibold uppercase tracking-wider text-neutral-300 bg-neutralLab-850 border border-neutral-800 px-3 py-1 rounded-lg">
                        Amostra 1 de 5
                    </span>
                    <span id="stimulus-code-badge" class="hidden text-xs font-mono text-indigo-400 bg-indigo-500/10 border border-indigo-500/20 px-2.5 py-1 rounded-lg">
                        STIM_01
                    </span>
                </div>
                <span class="text-xs text-neutral-500 hidden sm:inline">
                    Atalhos: teclas <kbd class="px-1.5 py-0.5 bg-neutralLab-850 border border-neutral-700 rounded text-neutral-300 font-mono">1</kbd>
                    <kbd class="px-1.5 py-0.5 bg-neutralLab-850 border border-neutral-700 rounded text-neutral-300 font-mono">2</kbd>
                    <kbd class="px-1.5 py-0.5 bg-neutralLab-850 border border-neutral-700 rounded text-neutral-300 font-mono">3</kbd>
                    <kbd class="px-1.5 py-0.5 bg-neutralLab-850 border border-neutral-700 rounded text-neutral-300 font-mono">Enter</kbd>
                </span>
            </div>

            <!-- Viewport do Estímulo Visual (Canvas Procedural Calibrado) -->
            <div class="w-full bg-neutralLab-900 border border-neutral-800 rounded-2xl p-2 sm:p-3 shadow-2xl mb-5 relative overflow-hidden">
                <div id="canvas-wrapper" class="w-full aspect-[16/9] rounded-xl overflow-hidden bg-[#141418] relative flex items-center justify-center">
                    <!-- <canvas id="stimulus-canvas" class="w-full h-full block"></canvas> -->
                </div>
            </div>

            <!-- Bloco da Pergunta Fixa e Opções -->
            <div class="w-full bg-neutralLab-850 border border-neutral-800 rounded-2xl p-5 sm:p-6 shadow-xl">
                <h2 class="text-base sm:text-lg font-semibold text-white mb-4 text-center sm:text-left">
                    Observando a imagem, o que você consegue identificar?
                </h2>

                <!-- As 3 Opções Fixas -->
                <div id="options-container" class="space-y-2.5" role="radiogroup" aria-label="Opções de percepção">
                    <button type="button" data-option="1" onclick="selectOption(1)"
                        class="option-card w-full text-left p-3.5 sm:p-4 rounded-xl bg-neutralLab-900 border border-neutral-700/90 hover:border-neutral-500 transition-all flex items-center justify-between group cursor-pointer">
                        <div class="flex items-center gap-3.5">
                            <span class="option-key w-7 h-7 rounded-lg bg-neutralLab-850 border border-neutral-700 flex items-center justify-center font-mono text-xs font-semibold text-neutral-400 group-hover:text-white transition-colors">
                                1
                            </span>
                            <span class="text-sm sm:text-base font-medium text-neutral-200 group-hover:text-white">
                                O objeto A está mais distante que o B
                            </span>
                        </div>
                        <span class="option-check w-5 h-5 rounded-full border border-neutral-600 flex items-center justify-center transition-all">
                            <span class="w-2.5 h-2.5 rounded-full bg-indigo-500 scale-0 transition-transform"></span>
                        </span>
                    </button>

                    <button type="button" data-option="2" onclick="selectOption(2)"
                        class="option-card w-full text-left p-3.5 sm:p-4 rounded-xl bg-neutralLab-900 border border-neutral-700/90 hover:border-neutral-500 transition-all flex items-center justify-between group cursor-pointer">
                        <div class="flex items-center gap-3.5">
                            <span class="option-key w-7 h-7 rounded-lg bg-neutralLab-850 border border-neutral-700 flex items-center justify-center font-mono text-xs font-semibold text-neutral-400 group-hover:text-white transition-colors">
                                2
                            </span>
                            <span class="text-sm sm:text-base font-medium text-neutral-200 group-hover:text-white">
                                O objeto B está mais distante que o A
                            </span>
                        </div>
                        <span class="option-check w-5 h-5 rounded-full border border-neutral-600 flex items-center justify-center transition-all">
                            <span class="w-2.5 h-2.5 rounded-full bg-indigo-500 scale-0 transition-transform"></span>
                        </span>
                    </button>

                    <button type="button" data-option="3" onclick="selectOption(3)"
                        class="option-card w-full text-left p-3.5 sm:p-4 rounded-xl bg-neutralLab-900 border border-neutral-700/90 hover:border-neutral-500 transition-all flex items-center justify-between group cursor-pointer">
                        <div class="flex items-center gap-3.5">
                            <span class="option-key w-7 h-7 rounded-lg bg-neutralLab-850 border border-neutral-700 flex items-center justify-center font-mono text-xs font-semibold text-neutral-400 group-hover:text-white transition-colors">
                                3
                            </span>
                            <span class="text-sm sm:text-base font-medium text-neutral-200 group-hover:text-white">
                                Não sei identificar
                            </span>
                        </div>
                        <span class="option-check w-5 h-5 rounded-full border border-neutral-600 flex items-center justify-center transition-all">
                            <span class="w-2.5 h-2.5 rounded-full bg-indigo-500 scale-0 transition-transform"></span>
                        </span>
                    </button>
                </div>

                <!-- Rodapé de Ação (Regra 7: Liberado somente após seleção) -->
                <div class="mt-5 pt-4 border-t border-neutral-800 flex flex-col sm:flex-row items-center justify-between gap-3">
                    <div id="selection-feedback" class="text-xs font-mono text-neutral-500">
                        Selecione uma alternativa para habilitar o avanço.
                    </div>

                    <button type="button" id="next-question-btn" disabled onclick="handleNextQuestion()"
                        class="w-full sm:w-auto px-6 py-3 rounded-xl font-semibold text-sm transition-all flex items-center justify-center gap-2
                        bg-neutral-800 text-neutral-500 cursor-not-allowed
                        enabled:bg-indigo-600 enabled:hover:bg-indigo-500 enabled:text-white enabled:shadow-lg enabled:shadow-indigo-600/20 enabled:cursor-pointer">
                        <span id="next-btn-label">Próxima Pergunta</span>
                        <svg class="w-4 h-4" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M9 5l7 7-7 7"></path>
                        </svg>
                    </button>
                </div>
            </div>
        </section>

        <!-- ===================================================================== -->
        <!-- ETAPA 3: TELA DE CONCLUSÃO & EXPORTAÇÃO (VISÃO DO PESQUISADOR)        -->
        <!-- ===================================================================== -->
        <section id="screen-results" class="hidden w-full max-w-4xl bg-neutralLab-850 border border-neutral-800 rounded-2xl p-6 sm:p-8 shadow-2xl">
            <div class="flex flex-col sm:flex-row sm:items-center justify-between gap-4 border-b border-neutral-800 pb-6 mb-6">
                <div>
                    <div class="inline-flex items-center gap-2 px-2.5 py-1 rounded-md bg-emerald-500/15 text-emerald-400 font-mono text-xs font-medium mb-2">
                        <svg class="w-3.5 h-3.5" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M5 13l4 4L19 7"></path>
                        </svg>
                        <span>Coleta Finalizada com Sucesso</span>
                    </div>
                    <h2 class="text-2xl font-bold text-white">Obrigado pela sua participação!</h2>
                    <p id="participant-summary-subtitle" class="text-sm text-neutral-400 mt-1">
                        Amostras registradas e prontas para exportação científica.
                    </p>
                </div>

                <!-- Botões de Exportação -->
                <div class="flex flex-wrap items-center gap-2.5">
                    <button type="button" onclick="exportData('json')"
                        class="px-4 py-2.5 rounded-xl bg-indigo-600 hover:bg-indigo-500 text-white text-xs font-semibold transition-all flex items-center gap-2 shadow-lg shadow-indigo-600/20 cursor-pointer">
                        <svg class="w-4 h-4" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M4 16v1a3 3 0 003 3h10a3 3 0 003-3v-1m-4-4l-4 4m0 0l-4-4m4 4V4"></path>
                        </svg>
                        <span>Exportar JSON</span>
                    </button>
                    <button type="button" onclick="exportData('csv')"
                        class="px-4 py-2.5 rounded-xl bg-neutralLab-900 hover:bg-neutralLab-800 border border-neutral-700 text-neutral-200 text-xs font-semibold transition-all flex items-center gap-2 cursor-pointer">
                        <svg class="w-4 h-4 text-emerald-400" fill="none" stroke="currentColor" viewBox="0 0 24 24">
                            <path stroke-linecap="round" stroke-linejoin="round" stroke-width="2" d="M9 17v-2m3 2v-4m3 4v-6m2 10H7a2 2 0 01-2-2V5a2 2 0 012-2h5.586a1 1 0 01.707.293l5.414 5.414a1 1 0 01.293.707V19a2 2 0 01-2 2z"></path>
                        </svg>
                        <span>Exportar CSV</span>
                    </button>
                    <button type="button" onclick="resetExperiment()"
                        class="px-4 py-2.5 rounded-xl bg-neutralLab-900 hover:bg-rose-950/40 border border-neutral-700 hover:border-rose-500/40 text-neutral-300 hover:text-rose-300 text-xs font-semibold transition-all cursor-pointer">
                        Reiniciar Teste
                    </button>
                </div>
            </div>

            <!-- Cards de Métricas Rápidas -->
            <div class="grid grid-cols-2 sm:grid-cols-4 gap-3 mb-6">
                <div class="bg-neutralLab-900 border border-neutral-800 rounded-xl p-3.5">
                    <div class="text-[11px] font-mono uppercase text-neutral-400">Amostras</div>
                    <div id="metric-total-samples" class="text-xl font-bold text-white mt-0.5">5 / 5</div>
                </div>
                <div class="bg-neutralLab-900 border border-neutral-800 rounded-xl p-3.5">
                    <div class="text-[11px] font-mono uppercase text-neutral-400">Tempo Médio</div>
                    <div id="metric-avg-rt" class="text-xl font-bold text-indigo-400 font-mono mt-0.5">0 ms</div>
                </div>
                <div class="bg-neutralLab-900 border border-neutral-800 rounded-xl p-3.5">
                    <div class="text-[11px] font-mono uppercase text-neutral-400">Tempo Total</div>
                    <div id="metric-total-rt" class="text-xl font-bold text-neutral-200 font-mono mt-0.5">0 ms</div>
                </div>
                <div class="bg-neutralLab-900 border border-neutral-800 rounded-xl p-3.5">
                    <div class="text-[11px] font-mono uppercase text-neutral-400">Concordância</div>
                    <div id="metric-accuracy" class="text-xl font-bold text-emerald-400 font-mono mt-0.5">0%</div>
                </div>
            </div>
            <!-- Área de Envio de respostas -->
             <div class="flex items-center justify-between mb-2">
                <button
                    type="button"
                    onclick="sendAnswers()"
                    class="w-full py-3.5 px-6 rounded-xl font-semibold text-sm transition-all flex items-center justify-center gap-2
                    bg-neutral-800 text-neutral-500
                    enabled:bg-indigo-600 enabled:hover:bg-indigo-500 enabled:text-white enabled:shadow-lg enabled:shadow-indigo-600/25 enabled:cursor-pointer">
                    <span id="parse-answers">Enviar Respostas</span>
                </button>
            </div>

            <!-- Tabela de Resumo das Amostras Coletadas -->
            <div class="mb-6">
                <h3 class="text-xs font-semibold uppercase tracking-wider text-neutral-300 mb-3">
                    Registro Individual das Respostas
                </h3>
                <div class="overflow-x-auto rounded-xl border border-neutral-800 bg-neutralLab-900">
                    <table class="w-full text-left border-collapse text-sm">
                        <thead>
                            <tr class="border-b border-neutral-800 text-[11px] font-mono uppercase text-neutral-400 bg-neutralLab-950/60">
                                <th class="py-3 px-4">#</th>
                                <th class="py-3 px-4">ID Imagem / Pista Visual</th>
                                <th class="py-3 px-4">Resposta Selecionada</th>
                                <th class="py-3 px-4 text-right">Tempo (ms)</th>
                            </tr>
                        </thead>
                        <tbody id="results-table-body" class="divide-y divide-neutral-800/80 text-neutral-300">
                            <!-- Preenchido via JS -->
                        </tbody>
                    </table>
                </div>
            </div>

            <!-- Pré-visualização do Payload JSON -->
            <div>
                <pre id="json-preview-box" class="w-full max-h-60 overflow-auto p-4 rounded-xl bg-neutralLab-950 border border-neutral-800 font-mono text-xs text-emerald-300/90 leading-relaxed hidden"></pre>
            </div>
        </section>

    </main>

    <!-- Toast de Notificação Discreto -->
    <div id="toast-notification" class="fixed bottom-5 left-1/2 -translate-x-1/2 z-50 px-4 py-2.5 rounded-xl bg-neutralLab-800 border border-neutral-700 text-xs font-medium text-white shadow-2xl opacity-0 pointer-events-none transition-opacity duration-200">
        Notificação
    </div>

    <!-- Rodapé Discreto -->
    <footer class="w-full max-w-5xl mx-auto px-4 sm:px-6 py-4 text-center text-[11px] text-neutral-500">
        Ambiente controlado e fechado • Voltado para fins acadêmicos
    </footer>

    <script>
        /**
         * ============================================================================
         * CONFIGURAÇÃO DOS ESTÍMULOS VISUAIS PROCEDURAIS (N = 5)
         * Cada estímulo testa uma pista monocular/pictórica clássica de profundidade:
         * 1. Oclusão (Sobreposição)
         * 2. Perspectiva Linear & Gradiente de Textura
         * 3. Tamanho Relativo & Elevação no Plano
         * 4. Sombreamento Projetado (Cast Shadows)
         * 5. Perspectiva Aérea (Névoa Atmosférica / Contraste)
         * ============================================================================
         */
        const STIMULI_DATASET_MOCK = [
            {
                id: "STIM_01_OCCLUSION",
                cueName: "Oclusão (Sobreposição)",
                groundTruth: 1, // 1 = Objeto A mais distante que B
                render: (ctx, w, h) => {
                    drawBaseGrid(ctx, w, h, false);
                    // Objeto A (mais distante - parcialmente ocluído por B)
                    drawIsometricCube(ctx, w * 0.45, h * 0.46, 86, "#F59E0B", "#B45309", "#78350F", "A", -42, -55);
                    // Objeto B (mais próximo - oclui o canto direito de A)
                    drawIsometricCube(ctx, w * 0.53, h * 0.53, 94, "#06B6D4", "#0E7490", "#164E63", "B", 48, 55);
                }
            },
            {
                id: "STIM_02_LINEAR_PERSPECTIVE",
                cueName: "Perspectiva Linear",
                groundTruth: 2, // 2 = Objeto B mais distante que A
                render: (ctx, w, h) => {
                    drawPerspectiveCorridor(ctx, w, h);
                    // Objeto A (mais próximo na base do corredor)
                    drawSphereWithShadow(ctx, w * 0.42, h * 0.68, 42, "#F59E0B", "A");
                    // Objeto B (mais distante próximo ao ponto de fuga)
                    drawSphereWithShadow(ctx, w * 0.54, h * 0.43, 21, "#06B6D4", "B");
                }
            },
            {
                id: "STIM_03_RELATIVE_SIZE",
                cueName: "Tamanho Relativo & Elevação",
                groundTruth: 1, // 1 = Objeto A mais distante que B
                render: (ctx, w, h) => {
                    drawBaseGrid(ctx, w, h, true);
                    // Objeto A (menor e mais alto no plano de terra = mais distante)
                    drawIsometricCube(ctx, w * 0.36, h * 0.39, 44, "#F59E0B", "#B45309", "#78350F", "A", -32, -32);
                    // Objeto B (maior e mais baixo no plano de terra = mais próximo)
                    drawIsometricCube(ctx, w * 0.62, h * 0.64, 88, "#06B6D4", "#0E7490", "#164E63", "B", 45, 45);
                }
            },
            {
                id: "STIM_04_CAST_SHADOWS",
                cueName: "Sombreamento & Contato",
                groundTruth: 2, // 2 = Objeto B mais distante que A
                render: (ctx, w, h) => {
                    // Plano iluminado
                    const grad = ctx.createLinearGradient(0, 0, 0, h);
                    grad.addColorStop(0, "#18181F");
                    grad.addColorStop(1, "#252530");
                    ctx.fillStyle = grad;
                    ctx.fillRect(0, 0, w, h);

                    // Linha de horizonte sutil
                    ctx.strokeStyle = "rgba(255,255,255,0.06)";
                    ctx.lineWidth = 1;
                    ctx.beginPath();
                    ctx.moveTo(0, h * 0.36);
                    ctx.lineTo(w, h * 0.36);
                    ctx.stroke();

                    // Objeto A (próximo ao solo frontal, sombra curta e nítida)
                    drawFloatingPrism(ctx, w * 0.38, h * 0.62, 68, 12, "#F59E0B", "A");
                    // Objeto B (recuado no plano e com sombra distante/difusa)
                    drawFloatingPrism(ctx, w * 0.63, h * 0.44, 48, 36, "#06B6D4", "B");
                }
            },
            {
                id: "STIM_05_AERIAL_PERSPECTIVE",
                cueName: "Perspectiva Aérea (Névoa)",
                groundTruth: 1, // 1 = Objeto A mais distante que B
                render: (ctx, w, h) => {
                    // Fundo atmosférico
                    const skyGrad = ctx.createLinearGradient(0, 0, 0, h);
                    skyGrad.addColorStop(0, "#242731");
                    skyGrad.addColorStop(1, "#16181F");
                    ctx.fillStyle = skyGrad;
                    ctx.fillRect(0, 0, w, h);

                    // Montanha/Plano distante com névoa
                    ctx.fillStyle = "rgba(148, 163, 184, 0.08)";
                    ctx.beginPath();
                    ctx.moveTo(0, h * 0.45);
                    ctx.lineTo(w * 0.35, h * 0.32);
                    ctx.lineTo(w * 0.72, h * 0.42);
                    ctx.lineTo(w, h * 0.30);
                    ctx.lineTo(w, h);
                    ctx.lineTo(0, h);
                    ctx.fill();

                    // Objeto A (baixo contraste / esmaecido pela névoa = distante)
                    drawFoggyCylinder(ctx, w * 0.37, h * 0.46, 54, 90, "rgba(245, 158, 11, 0.32)", "A", true);
                    // Objeto B (alto contraste / saturado = próximo)
                    drawFoggyCylinder(ctx, w * 0.63, h * 0.58, 66, 110, "#06B6D4", "B", false);
                }
            }
        ];

        const CUES = {
            PROJECTION: "Apenas Projeção",
            OCCLUSION: "Oclusão (Sobreposição)",
            LINEAR_PERSPECTIVE: "Perspectiva Linear"
        };

        const STIMULI_DATASET = [
            {
                id: "CG_01A_RAW",
                cueName: CUES.PROJECTION,
                imagePath: "assets/projection/01/01_orthographic.jpg",
            },
            {
                id: "CG_01B_RAW",
                cueName: CUES.PROJECTION,
                imagePath: "assets/projection/01/01_perspective.jpg",
            },
            {
                id: "CG_02A_RAW",
                cueName: CUES.PROJECTION,
                imagePath: "assets/projection/02/02_orthographic.jpg",
            },
            {
                id: "CG_02B_RAW",
                cueName: CUES.PROJECTION,
                imagePath: "assets/projection/02/02_perspective.jpg",
            },
            {
                id: "CG_03A_RAW",
                cueName: CUES.PROJECTION,
                imagePath: "assets/projection/03/03_orthographic.jpg",
            },
            {
                id: "CG_03B_RAW",
                cueName: CUES.PROJECTION,
                imagePath: "assets/projection/03/03_perspective.jpg",
            },
            {
                id: "CG_04A_OCCLUSION",
                cueName: CUES.OCCLUSION,
                imagePath: "assets/occlusion/04/04_orthographic.jpg",
            },
            {
                id: "CG_04B_OCCLUSION",
                cueName: CUES.OCCLUSION,
                imagePath: "assets/occlusion/04/04_perspective.jpg",
            },
            {
                id: "CG_05A_OCCLUSION",
                cueName: CUES.OCCLUSION,
                imagePath: "assets/occlusion/05/05_orthographic.jpg",
            },
            {
                id: "CG_05B_OCCLUSION",
                cueName: CUES.OCCLUSION,
                imagePath: "assets/occlusion/05/05_perspective.jpg",
            },
            {
                id: "CG_06A_OCCLUSION",
                cueName: CUES.OCCLUSION,
                imagePath: "assets/occlusion/06/06_orthographic.jpg",
            },
            {
                id: "CG_06B_OCCLUSION",
                cueName: CUES.OCCLUSION,
                imagePath: "assets/occlusion/06/06_perspective.jpg",
            },
            {
                id: "CG_07A_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/07/07_orthographic.jpg",
            },
            {
                id: "CG_07B_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/07/07_perspective.jpg",
            },
            {
                id: "CG_08A_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/08/08_orthographic.jpg",
            },
            {
                id: "CG_08B_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/08/08_perspective.jpg",
            },
            {
                id: "CG_09A_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/09/09_orthographic.jpg",
            },
            {
                id: "CG_09B_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/09/09_perspective.jpg",
            },
            {
                id: "CG_10A_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/10/10_orthographic.jpg",
            },
            {
                id: "CG_10B_LIN_PERSPECTIVE",
                cueName: CUES.LINEAR_PERSPECTIVE,
                imagePath: "assets/linear_perspective/10/10_perspective.jpg",
            },
        ];

        const ANSWER_LABELS = {
            1: "O objeto A está mais distante que o B",
            2: "O objeto B está mais distante que o A",
            3: "Não sei identificar"
        };

        // ============================================================================
        // ESTADO GLOBAL DO EXPERIMENTO
        // ============================================================================
        const state = {
            participant: {
                name: "",
                age_group: "",
                gender: ""
            },
            currentIndex: 0,
            selectedOption: null,
            stimulusStartTime: 0,       // performance.now() exato pós-renderização
            selectionResponseTime: 0,   // ms até o clique na opção
            responses: [],
            researcherMode: false,
            isLightMode: false,
            timerAnimationFrame: null
        };

        // ============================================================================
        // INICIALIZAÇÃO E VALIDAÇÃO DO FORMULÁRIO DEMOGRÁFICO
        // ============================================================================
        const formEl = document.getElementById("demographics-form");
        const nameInput = document.getElementById("participant-name");
        const startBtn = document.getElementById("start-experiment-btn");
        const helperText = document.getElementById("form-helper-text");
        const sceneCount = document.getElementById("scene-count");
        sceneCount.textContent = STIMULI_DATASET.length;

        function validateDemographicsForm() {
            const nameVal = nameInput.value.trim();
            const ageChecked = formEl.querySelector('input[name="age_group"]:checked');
            const genderChecked = formEl.querySelector('input[name="gender"]:checked');

            const isValid = nameVal.length >= 2 && ageChecked && genderChecked;
            startBtn.disabled = !isValid;

            if (isValid) {
                helperText.textContent = "Dados validados. Pronto para iniciar a coleta.";
                helperText.className = "text-center text-xs text-emerald-400 mt-2.5";
            } else {
                helperText.textContent = "Preencha todos os campos obrigatórios para liberar o teste.";
                helperText.className = "text-center text-xs text-neutral-500 mt-2.5";
            }
        }

        formEl.addEventListener("input", validateDemographicsForm);
        formEl.addEventListener("change", validateDemographicsForm);

        formEl.addEventListener("submit", (e) => {
            e.preventDefault();
            if (startBtn.disabled) return;

            state.participant = {
                name: nameInput.value.trim(),
                age_group: formEl.querySelector('input[name="age_group"]:checked').value,
                gender: formEl.querySelector('input[name="gender"]:checked').value
            };

            startExperiment();
        });

        // ============================================================================
        // CONTROLE DE FLUXO DO EXPERIMENTO
        // ============================================================================
        function startExperiment() {
            state.currentIndex = 0;
            state.responses = [];
            state.selectedOption = null;

            document.getElementById("screen-demographics").classList.add("hidden");
            document.getElementById("screen-results").classList.add("hidden");
            document.getElementById("screen-experiment").classList.remove("hidden");
            document.getElementById("top-progress-container").classList.remove("hidden");

            loadStimulus(0);
        }

        function loadStimulus(index) {
            state.currentIndex = index;
            state.selectedOption = null;
            state.selectionResponseTime = 0;

            const total = STIMULI_DATASET.length;
            const currentStim = STIMULI_DATASET[index];

            // Atualiza barra de progresso e indicadores
            const progressPercent = ((index) / total) * 100;
            document.getElementById("top-progress-bar").style.width = `${progressPercent}%`;
            document.getElementById("sample-counter").textContent = `Amostra ${index + 1} de ${total}`;
            document.getElementById("stimulus-code-badge").textContent = currentStim.id;

            // Reseta visual das opções
            document.querySelectorAll(".option-card").forEach(card => {
                card.classList.remove("border-indigo-500", "bg-indigo-500/10", "ring-2", "ring-indigo-500/20");
                card.classList.add("border-neutral-700/90", "bg-neutralLab-900");
                const dot = card.querySelector(".option-check span");
                dot.classList.remove("scale-100");
                dot.classList.add("scale-0");
                const keyBadge = card.querySelector(".option-key");
                keyBadge.classList.remove("bg-indigo-600", "text-white", "border-indigo-500");
            });

            // Bloqueia botão de avançar (Regra 7)
            const nextBtn = document.getElementById("next-question-btn");
            nextBtn.disabled = true;
            document.getElementById("next-btn-label").textContent =
                index === total - 1 ? "Finalizar Coleta" : "Próxima Pergunta";
            document.getElementById("selection-feedback").textContent =
                "Selecione uma alternativa para habilitar o avanço.";
            document.getElementById("selection-feedback").className = "text-xs font-mono text-neutral-500";

            // Renderiza o estímulo no Canvas e inicia o cronômetro no exato frame de pintura
            // const canvas = document.getElementById("stimulus-canvas");
            const wrapper = document.getElementById("canvas-wrapper");
            wrapper.classList.remove("stimulus-fade");
            void wrapper.offsetWidth; // Reflow para reiniciar animação
            wrapper.classList.add("stimulus-fade");

            renderCurrentImage();

            // Sincroniza o início do cronômetro com o próximo frame de pintura do navegador
            requestAnimationFrame(() => {
                state.stimulusStartTime = performance.now();
                updateHudState("Coletando Resposta", currentStim.id);
                startLiveTimerLoop();
            });
        }

        function renderCurrentCanvas() {
            const canvas = document.getElementById("stimulus-canvas");
            const wrapper = document.getElementById("canvas-wrapper");
            if (!canvas || !wrapper) return;

            const dpr = window.devicePixelRatio || 1;
            const rect = wrapper.getBoundingClientRect();
            canvas.width = rect.width * dpr;
            canvas.height = rect.height * dpr;

            const ctx = canvas.getContext("2d");
            ctx.scale(dpr, dpr);
            ctx.clearRect(0, 0, rect.width, rect.height);

            const stimulus = STIMULI_DATASET[state.currentIndex];
            if (stimulus) {
                stimulus.render(ctx, rect.width, rect.height);
            }
        }
        
        function renderCurrentImage() {
            const wrapper = document.getElementById("canvas-wrapper");
            if (!wrapper) return;

            const stimulus = STIMULI_DATASET[state.currentIndex];
            if (stimulus) {
                wrapper.innerHTML = `<img src="${stimulus.imagePath}" alt="${stimulus.id} - ${stimulus.cueName}" class="w-full h-full object-contain rounded-xl">`;
            }
        }

        // Redimensionamento responsivo do Canvas
        // window.addEventListener("resize", () => {
        //     if (!document.getElementById("screen-experiment").classList.contains("hidden")) {
        //         renderCurrentCanvas();
        //     }
        // });

        /**
         * Registra a seleção do usuário e calcula o tempo exato em milissegundos (ms)
         */
        function selectOption(optionNumber) {
            const now = performance.now();
            const elapsedMs = Math.round(now - state.stimulusStartTime);

            state.selectedOption = optionNumber;
            state.selectionResponseTime = elapsedMs;

            // Atualiza UI dos cards
            document.querySelectorAll(".option-card").forEach(card => {
                const cardOpt = Number(card.getAttribute("data-option"));
                const dot = card.querySelector(".option-check span");
                const keyBadge = card.querySelector(".option-key");

                if (cardOpt === optionNumber) {
                    card.classList.remove("border-neutral-700/90", "bg-neutralLab-900");
                    card.classList.add("border-indigo-500", "bg-indigo-500/10", "ring-2", "ring-indigo-500/20");
                    dot.classList.remove("scale-0");
                    dot.classList.add("scale-100");
                    keyBadge.classList.add("bg-indigo-600", "text-white", "border-indigo-500");
                } else {
                    card.classList.remove("border-indigo-500", "bg-indigo-500/10", "ring-2", "ring-indigo-500/20");
                    card.classList.add("border-neutral-700/90", "bg-neutralLab-900");
                    dot.classList.remove("scale-100");
                    dot.classList.add("scale-0");
                    keyBadge.classList.remove("bg-indigo-600", "text-white", "border-indigo-500");
                }
            });

            // Libera o botão de avançar (Regra 7)
            const nextBtn = document.getElementById("next-question-btn");
            nextBtn.disabled = false;

            const feedbackEl = document.getElementById("selection-feedback");
            feedbackEl.textContent = `Opção ${optionNumber} selecionada (${elapsedMs} ms)`;
            feedbackEl.className = "text-xs font-mono text-emerald-400";

            document.getElementById("hud-last-rt").textContent = `${elapsedMs} ms (Opt ${optionNumber})`;
        }

        /**
         * Avança para a próxima pergunta ou encerra a coleta
         */
        function handleNextQuestion() {
            if (state.selectedOption === null) return;

            const confirmTimestamp = performance.now();
            const totalTransitionMs = Math.round(confirmTimestamp - state.stimulusStartTime);
            const currentStim = STIMULI_DATASET[state.currentIndex];

            // Salva o registro estruturado da amostra
            state.responses.push({
                question_id: state.currentIndex + 1,
                image_id: currentStim.id,
                visual_cue: currentStim.cueName,
                answer_code: state.selectedOption,
                answer: ANSWER_LABELS[state.selectedOption],
                is_expected_cue: state.selectedOption === currentStim.groundTruth,
                response_time_ms: state.selectionResponseTime,
                total_screen_time_ms: totalTransitionMs
            });

            if (state.currentIndex + 1 < STIMULI_DATASET.length) {
                loadStimulus(state.currentIndex + 1);
            } else {
                finishExperiment();
            }
        }

        // Suporte a atalhos de teclado (1, 2, 3 para selecionar; Enter para avançar)
        document.addEventListener("keydown", (e) => {
            const expScreen = document.getElementById("screen-experiment");
            if (expScreen.classList.contains("hidden")) return;

            if (e.key === "1" || e.key === "2" || e.key === "3") {
                selectOption(Number(e.key));
            } else if (e.key === "Enter" && state.selectedOption !== null) {
                e.preventDefault();
                handleNextQuestion();
            }
        });

        // ============================================================================
        // FINALIZAÇÃO, MÉTRICAS E EXPORTAÇÃO (JSON / CSV)
        // ============================================================================
        function finishExperiment() {
            stopLiveTimerLoop();
            document.getElementById("top-progress-bar").style.width = "100%";
            setTimeout(() => {
                document.getElementById("top-progress-container").classList.add("hidden");
            }, 300);

            document.getElementById("screen-experiment").classList.add("hidden");
            document.getElementById("screen-results").classList.remove("hidden");

            updateHudState("Coleta Concluída", "Finalizado");

            // Atualiza subtítulo com os dados do participante
            document.getElementById("participant-summary-subtitle").textContent =
                `Participante: ${state.participant.name} • ${state.participant.age_group} • ${state.participant.gender}`;

            // Calcula métricas estatísticas
            const totalSamples = state.responses.length;
            const totalRt = state.responses.reduce((acc, r) => acc + r.response_time_ms, 0);
            const avgRt = Math.round(totalRt / totalSamples);
            const expectedMatches = state.responses.filter(r => r.is_expected_cue).length;
            const accuracyPct = Math.round((expectedMatches / totalSamples) * 100);

            document.getElementById("metric-total-samples").textContent = `${totalSamples} / ${totalSamples}`;
            document.getElementById("metric-avg-rt").textContent = `${avgRt} ms`;
            document.getElementById("metric-total-rt").textContent = `${totalRt} ms`;
            document.getElementById("metric-accuracy").textContent = `${accuracyPct}%`;

            // Popula tabela de resultados
            const tbody = document.getElementById("results-table-body");
            tbody.innerHTML = state.responses.map(item => `
                <tr class="hover:bg-neutralLab-850/60 transition-colors">
                    <td class="py-3 px-4 font-mono text-xs text-neutral-400">0${item.question_id}</td>
                    <td class="py-3 px-4">
                        <div class="font-mono text-xs text-indigo-400">${item.image_id}</div>
                        <div class="text-xs text-neutral-500">${item.visual_cue}</div>
                    </td>
                    <td class="py-3 px-4 text-sm text-neutral-200">${item.answer}</td>
                    <td class="py-3 px-4 text-right font-mono text-xs font-semibold text-amber-400">${item.response_time_ms} ms</td>
                </tr>
            `).join("");

            // Renderiza JSON estruturado
            const payload = buildScientificPayload();
            document.getElementById("json-preview-box").textContent = JSON.stringify(payload, null, 2);
        }

        function buildScientificPayload() {
            return {
                experiment_metadata: {
                    study: "Estudo de Percepção Espacial em Computação Gráfica",
                    protocol_version: "2.4",
                    timestamp_iso: new Date().toISOString(),
                    total_stimuli: STIMULI_DATASET.length
                },
                participant: {
                    name: state.participant.name,
                    age_group: state.participant.age_group,
                    gender: state.participant.gender
                },
                samples: state.responses.map(r => ({
                    question_id: r.question_id,
                    image_id: r.image_id,
                    visual_cue: r.visual_cue,
                    answer_code: r.answer_code,
                    answer: r.answer,
                    response_time_ms: r.response_time_ms
                }))
            };
        }

        function exportData(format) {
            const payload = buildScientificPayload();
            const safeName = state.participant.name.replace(/[^a-z0-9]/gi, '_').toLowerCase() || 'participante';
            const filename = `amostra_cg_${safeName}_${Date.now()}.${format}`;

            let content = "";
            let mimeType = "";

            if (format === "json") {
                content = JSON.stringify(payload, null, 2);
                mimeType = "application/json;charset=utf-8;";
            } else if (format === "csv") {
                const headers = ["participant_name", "age_group", "gender", "timestamp", "question_id", "image_id", "visual_cue", "answer_code", "answer", "response_time_ms"];
                const rows = payload.samples.map(s => [
                    `"${payload.participant.name.replace(/"/g, '""')}"`,
                    `"${payload.participant.age_group}"`,
                    `"${payload.participant.gender}"`,
                    `"${payload.experiment_metadata.timestamp_iso}"`,
                    s.question_id,
                    `"${s.image_id}"`,
                    `"${s.visual_cue}"`,
                    s.answer_code,
                    `"${s.answer}"`,
                    s.response_time_ms
                ].join(","));
                content = [headers.join(","), ...rows].join("\n");
                mimeType = "text/csv;charset=utf-8;";
            }

            const blob = new Blob([content], { type: mimeType });
            const url = URL.createObjectURL(blob);
            const link = document.createElement("a");
            link.href = url;
            link.download = filename;
            document.body.appendChild(link);
            link.click();
            document.body.removeChild(link);
            URL.revokeObjectURL(url);

            showToast(`Arquivo ${format.toUpperCase()} exportado com sucesso!`);
        }

        function copyJsonPayload() {
            const text = document.getElementById("json-preview-box").textContent;
            const textarea = document.createElement("textarea");
            textarea.value = text;
            document.body.appendChild(textarea);
            textarea.select();
            document.execCommand("copy");
            document.body.removeChild(textarea);
            
            const label = document.getElementById("copy-json-label");
            label.textContent = "Copiado!";
            showToast("JSON copiado para a área de transferência.");
            setTimeout(() => { label.textContent = "Copiar JSON"; }, 2000);
        }
        
        async function sendAnswers() {
            const text = document.getElementById("json-preview-box").textContent;
            const WEB_APP_URL = "https://script.google.com/macros/s/AKfycbyUZ7vdCALgQergcVsYEDrqVZjBOEzIjfvmOZeQ-dO67F-qrCwMxr-M-ZQWYIAUOOo1fA/exec";
            const TOKEN = "cg-exp-2026-x9k2"
            
            const buttonText = document.getElementById("parse-answers");
            buttonText.textContent = "Enviando...";
            
            await fetch(WEB_APP_URL, {
                method: "POST",
                mode: "no-cors",
                headers: {
                    "Content-Type": "text/plain;charset=utf-8"
                },
                body: JSON.stringify({
                    ...JSON.parse(text),
                    token: TOKEN
                })
            })
            .then(() => {
                buttonText.textContent = "Enviado com Sucesso!";
                buttonText.classList.add("text-emerald-400");
                buttonText.disabled = true;
            })
            .catch((err) => {
                console.error(err);
                buttonText.textContent = "Erro ao enviar - Tente novamente";
                buttonText.classList.add("text-rose-400");
            });
        }

        function resetExperiment() {
            stopLiveTimerLoop();
            formEl.reset();
            validateDemographicsForm();

            document.getElementById("screen-results").classList.add("hidden");
            document.getElementById("screen-experiment").classList.add("hidden");
            document.getElementById("screen-demographics").classList.remove("hidden");
            document.getElementById("top-progress-container").classList.add("hidden");

            updateHudState("Aguardando Início", "-");
            document.getElementById("hud-live-timer").textContent = "0 ms";
            document.getElementById("hud-last-rt").textContent = "-";
        }

        // ============================================================================
        // TELEMETRIA EM TEMPO REAL & CALIBRAÇÃO DE AMBIENTE
        // ============================================================================
        function toggleResearcherMode() {
            state.researcherMode = !state.researcherMode;
            const hud = document.getElementById("researcher-hud");
            const label = document.getElementById("researcher-status-label");
            const badge = document.getElementById("stimulus-code-badge");

            if (state.researcherMode) {
                hud.classList.remove("hidden");
                badge.classList.remove("hidden");
                label.textContent = "ON";
                label.className = "text-emerald-400";
            } else {
                hud.classList.add("hidden");
                badge.classList.add("hidden");
                label.textContent = "OFF";
                label.className = "text-indigo-400";
            }
        }

        function toggleCalibrationTheme() {
            state.isLightMode = !state.isLightMode;
            document.documentElement.classList.toggle("light-mode", state.isLightMode);
            document.getElementById("theme-icon-sun").classList.toggle("hidden", !state.isLightMode);
            document.getElementById("theme-icon-moon").classList.toggle("hidden", state.isLightMode);
            showToast(state.isLightMode ? "Fundo neutro claro ativado (#F4F4F6)" : "Fundo neutro escuro calibrado (#18181C)");
        }

        function updateHudState(statusText, stimulusText) {
            document.getElementById("hud-state").textContent = statusText;
            document.getElementById("hud-stimulus").textContent = stimulusText;
        }

        function startLiveTimerLoop() {
            stopLiveTimerLoop();
            function tick() {
                if (!document.getElementById("screen-experiment").classList.contains("hidden")) {
                    const elapsed = Math.round(performance.now() - state.stimulusStartTime);
                    document.getElementById("hud-live-timer").textContent = `${elapsed} ms`;
                    state.timerAnimationFrame = requestAnimationFrame(tick);
                }
            }
            state.timerAnimationFrame = requestAnimationFrame(tick);
        }

        function stopLiveTimerLoop() {
            if (state.timerAnimationFrame) {
                cancelAnimationFrame(state.timerAnimationFrame);
                state.timerAnimationFrame = null;
            }
        }

        function showToast(msg) {
            const toast = document.getElementById("toast-notification");
            toast.textContent = msg;
            toast.classList.remove("opacity-0");
            toast.classList.add("opacity-100");
            setTimeout(() => {
                toast.classList.remove("opacity-100");
                toast.classList.add("opacity-0");
            }, 2400);
        }

        // ============================================================================
        // FUNÇÕES AUXILIARES DE RENDERIZAÇÃO PROCEDURAL 3D / ISOMÉTRICA NO CANVAS
        // ============================================================================
        function drawBaseGrid(ctx, w, h, withHorizon) {
            ctx.fillStyle = "#141418";
            ctx.fillRect(0, 0, w, h);

            const horizonY = withHorizon ? h * 0.28 : 0;
            if (withHorizon) {
                const sky = ctx.createLinearGradient(0, 0, 0, horizonY);
                sky.addColorStop(0, "#101014");
                sky.addColorStop(1, "#1C1C24");
                ctx.fillStyle = sky;
                ctx.fillRect(0, 0, w, horizonY);
            }

            ctx.strokeStyle = "rgba(255, 255, 255, 0.045)";
            ctx.lineWidth = 1;
            const step = 36;
            for (let x = 0; x < w; x += step) {
                ctx.beginPath();
                ctx.moveTo(x, horizonY);
                ctx.lineTo(x, h);
                ctx.stroke();
            }
            for (let y = horizonY; y < h; y += step) {
                ctx.beginPath();
                ctx.moveTo(0, y);
                ctx.lineTo(w, y);
                ctx.stroke();
            }
        }

        function drawPerspectiveCorridor(ctx, w, h) {
            ctx.fillStyle = "#131317";
            ctx.fillRect(0, 0, w, h);

            const vpX = w * 0.56;
            const vpY = h * 0.36;

            // Linhas convergentes de perspectiva linear
            ctx.strokeStyle = "rgba(129, 140, 248, 0.16)";
            ctx.lineWidth = 1.2;
            const rays = 14;
            for (let i = 0; i <= rays; i++) {
                const bottomX = (w / rays) * i;
                ctx.beginPath();
                ctx.moveTo(vpX, vpY);
                ctx.lineTo(bottomX, h);
                ctx.stroke();
            }

            // Linhas horizontais com espaçamento logarítmico (gradiente de textura)
            for (let i = 1; i <= 10; i++) {
                const t = Math.pow(i / 10, 1.8);
                const y = vpY + (h - vpY) * t;
                ctx.beginPath();
                ctx.moveTo(0, y);
                ctx.lineTo(w, y);
                ctx.stroke();
            }
        }

        function drawIsometricCube(ctx, cx, cy, size, topColor, leftColor, rightColor, label, labelOffsetX, labelOffsetY) {
            const dx = size * 0.866;
            const dy = size * 0.5;

            // Sombra de contato
            ctx.fillStyle = "rgba(0, 0, 0, 0.45)";
            ctx.beginPath();
            ctx.ellipse(cx, cy + size * 0.95, dx * 1.05, dy * 0.65, 0, 0, Math.PI * 2);
            ctx.fill();

            // Face Superior
            ctx.fillStyle = topColor;
            ctx.beginPath();
            ctx.moveTo(cx, cy - size);
            ctx.lineTo(cx + dx, cy - dy);
            ctx.lineTo(cx, cy);
            ctx.lineTo(cx - dx, cy - dy);
            ctx.closePath();
            ctx.fill();

            // Face Esquerda
            ctx.fillStyle = leftColor;
            ctx.beginPath();
            ctx.moveTo(cx - dx, cy - dy);
            ctx.lineTo(cx, cy);
            ctx.lineTo(cx, cy + size);
            ctx.lineTo(cx - dx, cy + dy);
            ctx.closePath();
            ctx.fill();

            // Face Direita
            ctx.fillStyle = rightColor;
            ctx.beginPath();
            ctx.moveTo(cx, cy);
            ctx.lineTo(cx + dx, cy - dy);
            ctx.lineTo(cx + dx, cy + dy);
            ctx.lineTo(cx, cy + size);
            ctx.closePath();
            ctx.fill();

            // Contorno nítido
            ctx.strokeStyle = "rgba(255,255,255,0.18)";
            ctx.lineWidth = 1.2;
            ctx.stroke();

            drawObjectTag(ctx, cx, cy - size * 0.35, cx + labelOffsetX, cy + labelOffsetY, label, topColor);
        }

        function drawSphereWithShadow(ctx, cx, cy, radius, color, label) {
            // Sombra elíptica no chão
            ctx.fillStyle = "rgba(0, 0, 0, 0.55)";
            ctx.beginPath();
            ctx.ellipse(cx + radius * 0.25, cy + radius * 0.92, radius * 1.1, radius * 0.35, 0, 0, Math.PI * 2);
            ctx.fill();

            // Esfera sombreada (Phong procedural)
            const grad = ctx.createRadialGradient(
                cx - radius * 0.35, cy - radius * 0.35, radius * 0.1,
                cx, cy, radius
            );
            grad.addColorStop(0, "#FFFFFF");
            grad.addColorStop(0.25, color);
            grad.addColorStop(1, "#090D16");

            ctx.fillStyle = grad;
            ctx.beginPath();
            ctx.arc(cx, cy, radius, 0, Math.PI * 2);
            ctx.fill();

            drawObjectTag(ctx, cx, cy, cx - radius - 26, cy - radius - 14, label, color);
        }

        function drawFloatingPrism(ctx, cx, cy, size, elevation, color, label) {
            // Sombra projetada deslocada pela elevação
            ctx.fillStyle = "rgba(0, 0, 0, 0.48)";
            ctx.beginPath();
            ctx.ellipse(cx + elevation * 0.6, cy + size * 0.65 + elevation, size * 0.85, size * 0.32, 0, 0, Math.PI * 2);
            ctx.fill();

            // Bloco 3D
            ctx.fillStyle = color;
            ctx.beginPath();
            ctx.roundRect(cx - size * 0.6, cy - size * 0.5, size * 1.2, size, 10);
            ctx.fill();

            ctx.strokeStyle = "rgba(255,255,255,0.25)";
            ctx.lineWidth = 1.5;
            ctx.stroke();

            drawObjectTag(ctx, cx, cy, cx, cy - size * 0.85, label, color);
        }

        function drawFoggyCylinder(ctx, cx, cy, width, height, color, label, isFoggy) {
            // Corpo do cilindro
            ctx.fillStyle = color;
            ctx.beginPath();
            ctx.roundRect(cx - width / 2, cy - height / 2, width, height, 8);
            ctx.fill();

            // Topo elíptico
            ctx.fillStyle = isFoggy ? "rgba(255, 255, 255, 0.14)" : "rgba(255, 255, 255, 0.28)";
            ctx.beginPath();
            ctx.ellipse(cx, cy - height / 2 + 4, width / 2, 10, 0, 0, Math.PI * 2);
            ctx.fill();

            const badgeColor = isFoggy ? "#F59E0B" : "#06B6D4";
            drawObjectTag(ctx, cx, cy, cx, cy - height / 2 - 28, label, badgeColor);
        }

        /**
         * Desenha uma etiqueta de alta legibilidade ("A" ou "B") conectada ao objeto
         */
        function drawObjectTag(ctx, targetX, targetY, tagX, tagY, text, accentColor) {
            // Linha guia sutil
            ctx.strokeStyle = accentColor;
            ctx.lineWidth = 1.5;
            ctx.setLineDash([3, 3]);
            ctx.beginPath();
            ctx.moveTo(targetX, targetY);
            ctx.lineTo(tagX, tagY);
            ctx.stroke();
            ctx.setLineDash([]);

            // Pílula da etiqueta
            const boxSize = 28;
            ctx.fillStyle = "#121216";
            ctx.beginPath();
            ctx.roundRect(tagX - boxSize / 2, tagY - boxSize / 2, boxSize, boxSize, 7);
            ctx.fill();

            ctx.strokeStyle = accentColor;
            ctx.lineWidth = 2;
            ctx.stroke();

            // Letra A ou B
            ctx.fillStyle = "#FFFFFF";
            ctx.font = "bold 14px 'JetBrains Mono', monospace";
            ctx.textAlign = "center";
            ctx.textBaseline = "middle";
            ctx.fillText(text, tagX, tagY + 1);
        }
    </script>
</body>
</html>