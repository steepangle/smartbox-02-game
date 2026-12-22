#ifndef INDEX_H
#define INDEX_H

#include <Arduino.h>

const char html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>SmartBox - AndF</title>
    <meta name="description" content="SmartBox - AndF">
    <meta name="keywords" content="SmartBox - AndF">
    <meta name="author" content="HTBLuVA Salzburg | Elektronik und Biomedizin | Florian Andriska">

    <style>
        :root {
            --bg-dark: #090d16;
            --card-bg: rgba(255, 255, 255, 0.04);
            --card-border: rgba(255, 255, 255, 0.08);
            --text-main: #f8fafc;
            --text-muted: #94a3b8;
            --blue: #3b82f6;
            --green: #10b981;
            --red: #ef4444;
        }

        * {
            box-sizing: border-box;
        }

        body {
            margin: 0;
            padding: 0;
            background-color: var(--bg-dark);
            background-image:
                radial-gradient(circle at 15% 15%, rgba(59, 130, 246, 0.14) 0%, transparent 45%),
                radial-gradient(circle at 85% 30%, rgba(16, 185, 129, 0.10) 0%, transparent 45%),
                radial-gradient(circle at 50% 85%, rgba(236, 72, 153, 0.12) 0%, transparent 50%);
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Helvetica, Arial, sans-serif;
            display: flex;
            flex-direction: column;
            min-height: 100vh;
            color: var(--text-main);
        }

        header {
            text-align: center;
            padding: 32px 20px 10px 20px;
        }

        .badge {
            display: inline-block;
            padding: 4px 12px;
            font-size: 0.75rem;
            font-weight: 700;
            letter-spacing: 1.5px;
            color: #38bdf8;
            background: rgba(56, 189, 248, 0.1);
            border: 1px solid rgba(56, 189, 248, 0.25);
            border-radius: 999px;
            margin-bottom: 10px;
        }

        header h1 {
            font-size: 2.4rem;
            font-weight: 800;
            letter-spacing: -0.5px;
            margin: 0;
            background: linear-gradient(135deg, #ffffff 30%, #94a3b8 100%);
            background-clip: text;
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
        }

        .tabs {
            display: flex;
            gap: 8px;
            background: var(--card-bg);
            border: 1px solid var(--card-border);
            padding: 6px;
            border-radius: 14px;
            width: fit-content;
            margin: 18px auto 0 auto;
        }

        .tab {
            background: transparent;
            border: none;
            color: var(--text-muted);
            padding: 8px 18px;
            border-radius: 10px;
            font-size: 0.9rem;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.2s;
        }

        .tab.active {
            background: rgba(255, 255, 255, 0.12);
            color: var(--text-main);
        }

        .panel {
            display: none;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            flex-grow: 1;
            gap: 16px;
            padding: 20px;
            width: 100%;
            max-width: 420px;
            margin: 0 auto;
        }

        .panel.active {
            display: flex;
        }

        /* --- CONTROL PANEL --- */
        .button {
            position: relative;
            background: var(--card-bg);
            border: 1px solid var(--card-border);
            color: var(--text-main);
            width: 100%;
            padding: 20px 24px;
            border-radius: 18px;
            font-size: 1.2rem;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.25s cubic-bezier(0.4, 0, 0.2, 1);
            display: flex;
            align-items: center;
            justify-content: space-between;
            backdrop-filter: blur(12px);
            box-shadow: 0 4px 20px rgba(0, 0, 0, 0.25);
        }

        .btn-label {
            display: flex;
            align-items: center;
            gap: 12px;
        }

        .status-dot {
            width: 12px;
            height: 12px;
            border-radius: 50%;
            background: #334155;
            transition: all 0.25s ease;
        }

        .button:hover {
            transform: translateY(-2px);
            background: rgba(255, 255, 255, 0.08);
        }

        .button:active {
            transform: scale(0.98);
        }

        .blueButton .status-dot {
            box-shadow: inset 0 0 0 2px var(--blue);
        }

        .greenButton .status-dot {
            box-shadow: inset 0 0 0 2px var(--green);
        }

        .redButton .status-dot {
            box-shadow: inset 0 0 0 2px var(--red);
        }

        .blueButton.activeState {
            background: linear-gradient(135deg, rgba(59, 130, 246, 0.25), rgba(29, 78, 216, 0.45));
            border-color: #60a5fa;
            box-shadow: 0 0 25px rgba(59, 130, 246, 0.45);
        }

        .blueButton.activeState .status-dot {
            background: #60a5fa;
            box-shadow: 0 0 12px var(--blue);
        }

        .greenButton.activeState {
            background: linear-gradient(135deg, rgba(16, 185, 129, 0.25), rgba(4, 120, 87, 0.45));
            border-color: #34d399;
            box-shadow: 0 0 25px rgba(16, 185, 129, 0.45);
        }

        .greenButton.activeState .status-dot {
            background: #34d399;
            box-shadow: 0 0 12px var(--green);
        }

        .redButton.activeState {
            background: linear-gradient(135deg, rgba(239, 68, 68, 0.25), rgba(185, 28, 28, 0.45));
            border-color: #f87171;
            box-shadow: 0 0 25px rgba(239, 68, 68, 0.45);
        }

        .redButton.activeState .status-dot {
            background: #f87171;
            box-shadow: 0 0 12px var(--red);
        }

        .rainbowButton {
            margin-top: 6px;
            justify-content: center;
            gap: 10px;
            border: none;
            background: linear-gradient(90deg, #ec4899, #8b5cf6, #3b82f6, #10b981, #ec4899);
            background-size: 300% 100%;
            animation: rainbowShift 6s linear infinite;
            box-shadow: 0 6px 25px rgba(139, 92, 246, 0.4);
        }

        @keyframes rainbowShift {
            0% {
                background-position: 0% 50%;
            }

            100% {
                background-position: 100% 50%;
            }
        }

        /* --- MASTERMIND RGB LOCK-IN --- */
        .game-card {
            width: 100%;
            background: var(--card-bg);
            border: 1px solid var(--card-border);
            border-radius: 20px;
            padding: 20px;
            backdrop-filter: blur(12px);
        }

        .game-header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 12px;
            font-size: 0.9rem;
            color: var(--text-muted);
        }

        .game-status {
            text-align: center;
            font-weight: 600;
            font-size: 0.98rem;
            margin-bottom: 12px;
            min-height: 24px;
        }

        .rgb-mirror {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            gap: 8px;
            margin-bottom: 16px;
        }

        .rgb-pill {
            padding: 7px 8px;
            border-radius: 10px;
            font-size: 0.72rem;
            font-weight: 700;
            text-align: center;
            background: rgba(255, 255, 255, 0.03);
            border: 1px solid rgba(255, 255, 255, 0.08);
            color: var(--text-muted);
            transition: all 0.25s ease;
        }

        .rgb-pill.locked.blue {
            color: #eff6ff;
            border-color: #60a5fa;
            background: rgba(59, 130, 246, 0.35);
            box-shadow: 0 0 14px rgba(59, 130, 246, 0.5);
        }

        .rgb-pill.locked.green {
            color: #ecfdf5;
            border-color: #34d399;
            background: rgba(16, 185, 129, 0.35);
            box-shadow: 0 0 14px rgba(16, 185, 129, 0.5);
        }

        .rgb-pill.locked.red {
            color: #fef2f2;
            border-color: #f87171;
            background: rgba(239, 68, 68, 0.35);
            box-shadow: 0 0 14px rgba(239, 68, 68, 0.5);
        }

        .rgb-pill.floating {
            animation: floatPulse 1.1s ease-in-out infinite;
            color: #f8fafc;
            border-style: dashed;
        }

        .rgb-pill.floating.blue {
            border-color: #60a5fa;
        }

        .rgb-pill.floating.green {
            border-color: #34d399;
        }

        .rgb-pill.floating.red {
            border-color: #f87171;
        }

        @keyframes floatPulse {

            0%,
            100% {
                opacity: 0.45;
            }

            50% {
                opacity: 1;
            }
        }

        .slots {
            display: flex;
            justify-content: center;
            gap: 14px;
            margin-bottom: 18px;
        }

        .slot {
            width: 60px;
            height: 60px;
            border-radius: 16px;
            background: rgba(0, 0, 0, 0.35);
            border: 2px dashed rgba(255, 255, 255, 0.2);
            display: flex;
            align-items: center;
            justify-content: center;
            font-weight: 700;
            font-size: 0.85rem;
            transition: all 0.2s;
            cursor: pointer;
        }

        .slot.c-blue {
            background: var(--blue);
            border: 2px solid #93c5fd;
            box-shadow: 0 0 18px rgba(59, 130, 246, 0.5);
        }

        .slot.c-green {
            background: var(--green);
            border: 2px solid #6ee7b7;
            box-shadow: 0 0 18px rgba(16, 185, 129, 0.5);
        }

        .slot.c-red {
            background: var(--red);
            border: 2px solid #fca5a5;
            box-shadow: 0 0 18px rgba(239, 68, 68, 0.5);
        }

        .picker {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            gap: 10px;
            margin-bottom: 14px;
        }

        .pick-btn {
            border: none;
            border-radius: 12px;
            padding: 12px;
            font-weight: 700;
            color: white;
            cursor: pointer;
            transition: transform 0.15s, filter 0.15s;
        }

        .pick-btn:hover {
            filter: brightness(1.15);
        }

        .pick-btn:active {
            transform: scale(0.95);
        }

        .pick-blue {
            background: linear-gradient(135deg, #3b82f6, #1d4ed8);
        }

        .pick-green {
            background: linear-gradient(135deg, #10b981, #047857);
        }

        .pick-red {
            background: linear-gradient(135deg, #ef4444, #b91c1c);
        }

        .action-row {
            display: grid;
            grid-template-columns: 1fr 2fr;
            gap: 10px;
        }

        .btn-sec,
        .btn-primary {
            border: none;
            border-radius: 12px;
            padding: 12px;
            font-weight: 700;
            font-size: 0.95rem;
            cursor: pointer;
            color: white;
        }

        .btn-sec {
            background: rgba(255, 255, 255, 0.1);
        }

        .btn-primary {
            background: linear-gradient(135deg, #8b5cf6, #ec4899);
            box-shadow: 0 4px 15px rgba(139, 92, 246, 0.4);
        }

        .btn-primary:disabled {
            opacity: 0.4;
            cursor: not-allowed;
            box-shadow: none;
        }

        .history {
            margin-top: 16px;
            display: flex;
            flex-direction: column;
            gap: 8px;
            max-height: 170px;
            overflow-y: auto;
        }

        .history-row {
            display: flex;
            justify-content: space-between;
            align-items: center;
            background: rgba(0, 0, 0, 0.25);
            padding: 8px 14px;
            border-radius: 10px;
            font-size: 0.82rem;
        }

        .mini-dots {
            display: flex;
            gap: 6px;
            align-items: center;
        }

        .mini-color {
            width: 16px;
            height: 16px;
            border-radius: 50%;
        }

        .mc-blue {
            background: var(--blue);
        }

        .mc-green {
            background: var(--green);
        }

        .mc-red {
            background: var(--red);
        }

        footer {
            display: flex;
            flex-direction: column;
            align-items: center;
            padding: 24px 20px;
            background: rgba(9, 13, 22, 0.85);
            backdrop-filter: blur(16px);
            border-top: 1px solid var(--card-border);
            margin-top: auto;
            text-align: center;
        }

        footer p {
            margin: 4px 0;
            font-size: 0.88rem;
            color: var(--text-muted);
        }

        footer p.title-dept {
            color: var(--text-main);
            font-weight: 600;
            font-size: 0.95rem;
        }

        footer hr {
            width: 100%;
            max-width: 260px;
            border: none;
            border-top: 1px solid var(--card-border);
            margin: 12px 0;
        }

        footer a {
            color: #38bdf8;
            text-decoration: none;
        }

        footer svg {
            width: 130px;
            height: auto;
            margin: 8px 0 2px 0;
            opacity: 0.9;
        }
    </style>
</head>

<body>
    <header>
        <div class="badge">IoT Control &amp; Arcade</div>
        <h1>SmartBox - AndF</h1>
        <div class="tabs">
            <button class="tab active" data-tab="gamePanel">Mastermind</button>
            <button class="tab" data-tab="controlPanel">LED Control</button>
        </div>
    </header>

    <main id="gamePanel" class="panel active">
        <div class="game-card">
            <div class="game-header">
                <span>Attempts: <strong id="attemptsCount">0</strong> / 6</span>
                <button id="newGameBtn" class="btn-sec" style="padding:6px 12px;font-size:0.8rem;">Restart</button>
            </div>

            <div id="gameStatus" class="game-status">Shuffling code...</div>

            <div class="rgb-mirror">
                <div id="pill-blue" class="rgb-pill blue">BLUE: OFF</div>
                <div id="pill-green" class="rgb-pill green">GREEN: OFF</div>
                <div id="pill-red" class="rgb-pill red">RED: OFF</div>
            </div>

            <div class="slots" id="guessSlots">
                <div class="slot" data-idx="0">1</div>
                <div class="slot" data-idx="1">2</div>
                <div class="slot" data-idx="2">3</div>
            </div>

            <div class="picker">
                <button class="pick-btn pick-blue" data-color="blue">Blue</button>
                <button class="pick-btn pick-green" data-color="green">Green</button>
                <button class="pick-btn pick-red" data-color="red">Red</button>
            </div>

            <div class="action-row">
                <button id="clearBtn" class="btn-sec">Clear</button>
                <button id="submitBtn" class="btn-primary" disabled>Lock Guess</button>
            </div>

            <div class="history" id="historyList"></div>
        </div>
    </main>

    <main id="controlPanel" class="panel">
        <button id="led0" class="button blueButton">
            <span class="btn-label"><span>⚡</span> LED 0</span>
            <span class="status-dot"></span>
        </button>
        <button id="led1" class="button greenButton">
            <span class="btn-label"><span>⚡</span> LED 1</span>
            <span class="status-dot"></span>
        </button>
        <button id="led2" class="button redButton">
            <span class="btn-label"><span>⚡</span> LED 2</span>
            <span class="status-dot"></span>
        </button>
        <button id="blinkBtn" class="button rainbowButton">
            <span>✨</span> Rainbow Blink
        </button>
    </main>

    <footer>
        <p class="title-dept">Elektronik &amp; Technische Informatik</p>
        <!-- Cropped viewBox so the HTBLuVA text centers cleanly -->
        <svg version="1.1" id="Ebene_1" xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink"
            x="0px" y="0px" width="932.138px" height="535.961px" viewBox="0 -127.316 932.138 535.961"
            enable-background="new 0 -127.316 932.138 535.961" xml:space="preserve">
            <g>
                <g>
                    <path fill="#FFFFFF"
                        d="M416.947,118.676h14.975v37.952h35.499v-37.952h14.975v90.362h-14.975v-38.469h-35.499v38.469h-14.975V118.676z" />
                    <path fill="#FFFFFF"
                        d="M519.96,132.617h-23.754v-13.941h62.48v13.941h-23.754v76.421H519.96V132.617z" />
                    <path fill="#FFFFFF"
                        d="M572.755,118.676h32.273c9.811,0,18.072,2.71,23.107,7.745c4,4.002,6.066,9.036,6.066,15.232v0.387    c0,11.103-6.455,16.911-13.297,20.268c9.941,3.485,17.17,9.424,17.17,21.558v0.517c0,15.878-12.91,24.656-32.145,24.656h-33.176    V118.676z M619.227,144.105c0-7.616-5.551-12.005-15.232-12.005h-16.523v25.043h15.619c9.812,0,16.137-4.389,16.137-12.779    V144.105z M605.673,169.795h-18.201v25.818h18.848c10.326,0,16.781-4.519,16.781-12.78v-0.259    C623.1,174.7,617.034,169.795,605.673,169.795z" />
                    <path fill="#FFFFFF" d="M653.048,118.676h14.975v76.55h38.727v13.812h-53.701V118.676z" />
                    <path fill="#FFFFFF"
                        d="M718.237,186.447V140.62h14.586v41.696c0,9.553,4.52,14.846,12.135,14.846c7.617,0,12.91-5.68,12.91-15.104V140.62h14.715    v68.418h-14.715v-9.939c-3.873,6.066-9.295,11.23-18.59,11.23C725.981,210.329,718.237,201.164,718.237,186.447z" />
                    <path fill="#FFFFFF"
                        d="M781.36,118.676h16.266l22.203,68.288l22.203-68.288h15.748l-31.238,90.879h-13.812L781.36,118.676z" />
                    <path fill="#FFFFFF"
                        d="M884.503,118.159h14.459l33.176,90.879h-15.621l-7.486-21.3h-35.113l-7.486,21.3h-15.104L884.503,118.159z     M904.384,174.442l-12.91-36.274l-12.908,36.274H904.384z" />
                </g>
                <g>
                    <path fill="#FFFFFF"
                        d="M413.905,275.385l4.587-5.702c3.407,3.081,7.209,5.44,12.059,5.44c4.392,0,7.209-2.426,7.209-5.833v-0.065    c0-2.884-1.507-4.784-8.782-7.472c-8.716-3.276-13.238-6.488-13.238-13.828v-0.131c0-7.537,6.029-12.846,14.549-12.846    c5.309,0,10.225,1.704,14.418,5.374l-4.324,5.833c-3.146-2.556-6.619-4.325-10.289-4.325c-4.129,0-6.686,2.294-6.686,5.309v0.065    c0,3.211,1.704,4.915,9.503,7.93c8.521,3.277,12.452,6.816,12.452,13.501v0.131c0,8.061-6.291,13.238-14.877,13.238    C424.587,282.004,418.885,279.973,413.905,275.385z" />
                    <path fill="#FFFFFF"
                        d="M451.782,271.452v-0.327c0-7.472,4.98-11.142,12.322-11.142c3.275,0,5.635,0.59,7.994,1.377v-1.442    c0-4.653-2.752-7.078-7.471-7.078c-3.342,0-6.096,1.049-8.389,2.098l-2.098-5.898c3.342-1.639,6.816-2.753,11.469-2.753    c4.523,0,7.996,1.245,10.225,3.539c2.293,2.294,3.473,5.702,3.473,10.027v21.562h-7.273v-4.26    c-2.033,2.949-5.113,4.915-9.635,4.915C456.632,282.069,451.782,278.203,451.782,271.452z M472.165,269.749v-3.474    c-1.705-0.721-3.934-1.245-6.424-1.245c-4.26,0-6.75,2.162-6.75,5.832v0.132c0,3.473,2.426,5.439,5.637,5.505    C468.887,276.564,472.165,273.681,472.165,269.749z" />
                    <path fill="#FFFFFF" d="M488.876,234.097h7.404v47.317h-7.404V234.097z" />
                    <path fill="#FFFFFF"
                        d="M504.733,276.302l16.908-23.462h-16.318v-6.16h25.363v5.112l-16.908,23.462h16.842v6.16h-25.887V276.302z" />
                    <path fill="#FFFFFF"
                        d="M546.02,276.171v5.243h-7.404v-47.317h7.404v18.153c2.164-3.342,5.178-6.226,10.158-6.226    c6.947,0,13.502,5.833,13.502,17.563v0.918c0,11.665-6.488,17.563-13.502,17.563C551.134,282.069,548.118,279.251,546.02,276.171z     M562.208,264.375v-0.59c0-6.947-3.604-11.207-8.061-11.207s-8.258,4.325-8.258,11.141v0.656c0,6.815,3.801,11.141,8.258,11.141    C558.669,275.516,562.208,271.321,562.208,264.375z" />
                    <path fill="#FFFFFF"
                        d="M577.477,269.945V246.68h7.406v21.168c0,4.85,2.293,7.537,6.16,7.537s6.553-2.884,6.553-7.668V246.68h7.471v34.734h-7.471    v-5.046c-1.965,3.08-4.719,5.701-9.438,5.701C581.409,282.069,577.477,277.416,577.477,269.945z" />
                    <path fill="#FFFFFF"
                        d="M614.635,246.68h7.404v6.815c1.836-4.521,5.178-7.602,10.422-7.34v8.062h-0.328c-6.029,0-10.094,3.932-10.094,11.861    v15.336h-7.404V246.68z" />
                    <path fill="#FFFFFF"
                        d="M638.489,288.164l2.426-5.832c3.014,1.835,6.684,2.948,10.42,2.948c6.096,0,9.438-3.015,9.438-9.175v-3.342    c-2.426,3.407-5.439,6.095-10.486,6.095c-6.947,0-13.238-5.571-13.238-16.253v-0.263c0-10.748,6.357-16.318,13.238-16.318    c5.111,0,8.191,2.753,10.42,5.833v-5.178h7.406v29.099c0,5.177-1.377,8.979-3.932,11.534c-2.754,2.818-7.014,4.129-12.518,4.129    C646.878,291.441,642.487,290.327,638.489,288.164z M660.837,262.539v-0.131c0-6.095-3.865-9.896-8.322-9.896    c-4.521,0-7.996,3.735-7.996,9.896v0.065c0,6.161,3.539,9.962,7.996,9.962S660.837,268.569,660.837,262.539z" />
                </g>
                <g>
                    <g>
                        <rect x="72.553" fill="#FCBF00" width="63.657" height="63.658" />
                    </g>
                    <g>
                        <rect x="72.553" y="72.554" fill="#E68B00" width="63.657" height="63.66" />
                    </g>
                    <g>
                        <rect x="0.001" y="145.111" fill="#DB3F29" width="63.655" height="63.66" />
                    </g>
                    <g>
                        <rect x="72.553" y="217.668" fill="#9560A4" width="63.661" height="63.66" />
                    </g>
                    <g>
                        <rect x="145.11" y="145.111" fill="#D24592" width="63.659" height="63.66" />
                    </g>
                    <g>
                        <rect x="217.668" y="217.672" fill="#4F8FCC" width="63.657" height="63.658" />
                    </g>
                    <g>
                        <rect x="290.228" y="145.111" fill="#009D60" width="63.655" height="63.66" />
                    </g>
                    <g>
                        <rect x="217.668" y="72.554" fill="#AEBE38" width="63.657" height="63.66" />
                    </g>
                    <g>
                        <rect x="0.001" fill="#FCBF00" width="63.655" height="63.658" />
                    </g>
                </g>
            </g>
        </svg>
        <hr>
        <p>Smart Devices &amp; Digital Communication</p>
        <p><a href="http://www.htl-salzburg.ac.at" target="_blank">htl-salzburg.ac.at &UpperRightArrow;</a></p>
    </footer>

    <script>
        // --- TABS ---
        document.querySelectorAll('.tab').forEach(tab => {
            tab.addEventListener('click', () => {
                document.querySelectorAll('.tab, .panel').forEach(el => el.classList.remove('active'));
                tab.classList.add('active');
                document.getElementById(tab.dataset.tab).classList.add('active');
            });
        });

        // --- LED SYNC HELPER ---
        const ENDPOINT_MAP = { blue: '/led0', green: '/led1', red: '/led2' };
        const ledState = { blue: false, green: false, red: false };
        let pulseTimers = { blue: null, green: null, red: null };

        function syncControlBtn(color, isOn) {
            const idMap = { blue: 'led0', green: 'led1', red: 'led2' };
            const btn = document.getElementById(idMap[color]);
            if (btn) btn.classList.toggle('activeState', isOn);
        }

        async function setLed(color, targetOn) {
            if (ledState[color] === targetOn) return;
            ledState[color] = targetOn;
            syncControlBtn(color, targetOn);
            try {
                await fetch(ENDPOINT_MAP[color]);
            } catch (e) { }
        }

        function stopPulse(color) {
            if (pulseTimers[color]) {
                clearInterval(pulseTimers[color]);
                pulseTimers[color] = null;
            }
        }

        async function allLedsOff() {
            ['blue', 'green', 'red'].forEach(stopPulse);
            await Promise.all(['blue', 'green', 'red'].map(c => setLed(c, false)));
        }

        // --- CONTROL PANEL ---
        [
            { id: 'led0', color: 'blue' },
            { id: 'led1', color: 'green' },
            { id: 'led2', color: 'red' }
        ].forEach(({ id, color }) => {
            document.getElementById(id).addEventListener('click', async () => {
                stopPulse(color);
                await setLed(color, !ledState[color]);
            });
        });
        document.getElementById('blinkBtn').addEventListener('click', () => {
            fetch('/blink').catch(() => { });
        });

        // --- MASTERMIND: RGB LOCK-IN STRATEGY ---
        const COLORS = ['blue', 'green', 'red'];
        const MAX_ATTEMPTS = 6;

        let secret = [];
        let guess = [null, null, null];
        let attempts = 0;
        let gameOver = false;
        let busy = false;

        const slots = document.querySelectorAll('.slot');
        const submitBtn = document.getElementById('submitBtn');
        const statusEl = document.getElementById('gameStatus');
        const attemptsEl = document.getElementById('attemptsCount');
        const historyList = document.getElementById('historyList');

        const sleep = ms => new Promise(r => setTimeout(r, ms));

        function setPillState(color, mode) {
            const pill = document.getElementById(`pill-${color}`);
            pill.className = `rgb-pill ${color}`;
            if (mode === 'locked') {
                pill.classList.add('locked');
                pill.textContent = `${color.toUpperCase()}: LOCKED`;
            } else if (mode === 'floating') {
                pill.classList.add('floating');
                pill.textContent = `${color.toUpperCase()}: SHIFT`;
            } else {
                pill.textContent = `${color.toUpperCase()}: OFF`;
            }
        }

        async function runIntroAnimation() {
            const sweep = ['blue', 'green', 'red', 'green', 'blue'];
            await allLedsOff();
            for (const c of sweep) {
                await setLed(c, true);
                await sleep(110);
                await setLed(c, false);
            }
        }

        async function startNewGame() {
            if (busy) return;
            busy = true;
            submitBtn.disabled = true;

            secret = Array.from({ length: 3 }, () => COLORS[Math.floor(Math.random() * COLORS.length)]);
            guess = [null, null, null];
            attempts = 0;
            gameOver = false;
            attemptsEl.textContent = '0';
            historyList.innerHTML = '';
            ['blue', 'green', 'red'].forEach(c => setPillState(c, 'off'));
            renderSlots();

            statusEl.textContent = 'Shuffling secret code...';
            statusEl.style.color = '#38bdf8';
            await runIntroAnimation();

            statusEl.textContent = 'Lock in 3 colors — LEDs show exact vs. shifted.';
            statusEl.style.color = '#f8fafc';
            busy = false;
            renderSlots();
        }

        function renderSlots() {
            slots.forEach((slot, i) => {
                slot.className = 'slot' + (guess[i] ? ` c-${guess[i]}` : '');
                slot.textContent = guess[i] ? '' : (i + 1);
            });
            submitBtn.disabled = busy || gameOver || guess.includes(null);
        }

        document.querySelectorAll('.pick-btn').forEach(btn => {
            btn.addEventListener('click', () => {
                if (busy || gameOver) return;
                const emptyIdx = guess.indexOf(null);
                if (emptyIdx !== -1) {
                    guess[emptyIdx] = btn.dataset.color;
                    renderSlots();
                }
            });
        });

        slots.forEach(slot => {
            slot.addEventListener('click', () => {
                if (busy || gameOver) return;
                guess[Number(slot.dataset.idx)] = null;
                renderSlots();
            });
        });

        document.getElementById('clearBtn').addEventListener('click', () => {
            if (busy || gameOver) return;
            guess = [null, null, null];
            renderSlots();
        });

        document.getElementById('newGameBtn').addEventListener('click', startNewGame);

        function applyRgbStrategy(guessArr) {
            // Classify each color across the current guess:
            // 'locked'   = at least one exact positional match
            // 'floating' = in secret, no exact match yet
            // 'off'      = not in secret
            const statusByColor = { blue: 'off', green: 'off', red: 'off' };
            let exact = 0;
            let misplaced = 0;

            const sCopy = [...secret];
            const gCopy = [...guessArr];

            for (let i = 0; i < 3; i++) {
                if (gCopy[i] === sCopy[i]) {
                    exact++;
                    statusByColor[gCopy[i]] = 'locked';
                    sCopy[i] = gCopy[i] = null;
                }
            }
            for (let i = 0; i < 3; i++) {
                if (gCopy[i] !== null) {
                    const idx = sCopy.indexOf(gCopy[i]);
                    if (idx !== -1) {
                        misplaced++;
                        if (statusByColor[gCopy[i]] !== 'locked') {
                            statusByColor[gCopy[i]] = 'floating';
                        }
                        sCopy[idx] = null;
                    }
                }
            }

            // Apply to physical RGB LEDs + UI pills
            COLORS.forEach(async color => {
                stopPulse(color);
                const mode = statusByColor[color];
                setPillState(color, mode);

                if (mode === 'locked') {
                    await setLed(color, true);
                } else if (mode === 'floating') {
                    let on = false;
                    pulseTimers[color] = setInterval(() => {
                        on = !on;
                        setLed(color, on);
                    }, 420);
                } else {
                    await setLed(color, false);
                }
            });

            return { exact, misplaced, statusByColor };
        }

        submitBtn.addEventListener('click', async () => {
            if (busy || gameOver || guess.includes(null)) return;
            busy = true;
            submitBtn.disabled = true;

            attempts++;
            attemptsEl.textContent = attempts;

            const { exact, misplaced, statusByColor } = applyRgbStrategy(guess);

            const row = document.createElement('div');
            row.className = 'history-row';
            const badges = COLORS.map(c => {
                const tag = statusByColor[c] === 'locked' ? 'LOCK' : statusByColor[c] === 'floating' ? 'SHIFT' : 'OFF';
                return `<span class="rgb-pill ${c} ${statusByColor[c]}" style="padding:2px 6px;font-size:0.65rem;">${tag}</span>`;
            }).join('');
            row.innerHTML = `
                <div class="mini-dots">${guess.map(c => `<span class="mini-color mc-${c}"></span>`).join('')}</div>
                <div class="mini-dots">${badges}</div>
            `;
            historyList.prepend(row);

            if (exact === 3) {
                gameOver = true;
                statusEl.textContent = `Cracked in ${attempts} tries!`;
                statusEl.style.color = '#34d399';
                await allLedsOff();
                fetch('/blink').catch(() => { });
            } else if (attempts >= MAX_ATTEMPTS) {
                gameOver = true;
                statusEl.textContent = `Out of tries — code: ${secret.join(' · ')}`;
                statusEl.style.color = '#f87171';
                await allLedsOff();
                await setLed('red', true);
            } else {
                statusEl.textContent = `${exact} exact · ${misplaced} shifted`;
            }

            guess = [null, null, null];
            busy = false;
            renderSlots();
        });

        startNewGame();
    </script>
</body>

</html>
)rawliteral";

#endif