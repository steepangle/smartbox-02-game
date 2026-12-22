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

        * { box-sizing: border-box; }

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
            text-transform: uppercase;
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

        /* Mode Switcher Tabs */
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

        /* --- CONTROL PANEL BUTTONS --- */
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

        .btn-label { display: flex; align-items: center; gap: 12px; }

        .status-dot {
            width: 12px;
            height: 12px;
            border-radius: 50%;
            background: #334155;
            transition: all 0.25s ease;
        }

        .button:hover { transform: translateY(-2px); background: rgba(255, 255, 255, 0.08); }
        .button:active { transform: scale(0.98); }

        .blueButton .status-dot { box-shadow: inset 0 0 0 2px var(--blue); }
        .greenButton .status-dot { box-shadow: inset 0 0 0 2px var(--green); }
        .redButton .status-dot { box-shadow: inset 0 0 0 2px var(--red); }

        .blueButton.activeState {
            background: linear-gradient(135deg, rgba(59, 130, 246, 0.25), rgba(29, 78, 216, 0.45));
            border-color: #60a5fa;
            box-shadow: 0 0 25px rgba(59, 130, 246, 0.45);
        }
        .blueButton.activeState .status-dot { background: #60a5fa; box-shadow: 0 0 12px var(--blue); }

        .greenButton.activeState {
            background: linear-gradient(135deg, rgba(16, 185, 129, 0.25), rgba(4, 120, 87, 0.45));
            border-color: #34d399;
            box-shadow: 0 0 25px rgba(16, 185, 129, 0.45);
        }
        .greenButton.activeState .status-dot { background: #34d399; box-shadow: 0 0 12px var(--green); }

        .redButton.activeState {
            background: linear-gradient(135deg, rgba(239, 68, 68, 0.25), rgba(185, 28, 28, 0.45));
            border-color: #f87171;
            box-shadow: 0 0 25px rgba(239, 68, 68, 0.45);
        }
        .redButton.activeState .status-dot { background: #f87171; box-shadow: 0 0 12px var(--red); }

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
            0% { background-position: 0% 50%; }
            100% { background-position: 100% 50%; }
        }

        /* --- MASTERMIND GAME STYLES --- */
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
            margin-bottom: 14px;
            font-size: 0.9rem;
            color: var(--text-muted);
        }

        .game-status {
            text-align: center;
            font-weight: 600;
            font-size: 1rem;
            margin-bottom: 16px;
            min-height: 24px;
        }

        .legend {
            display: flex;
            justify-content: center;
            gap: 14px;
            font-size: 0.78rem;
            color: var(--text-muted);
            margin-bottom: 16px;
        }
        .legend span { display: flex; align-items: center; gap: 5px; }
        .peg-dot {
            width: 10px; height: 10px; border-radius: 50%; display: inline-block;
        }
        .peg-exact { background: var(--green); box-shadow: 0 0 8px var(--green); }
        .peg-misplaced { background: var(--blue); box-shadow: 0 0 8px var(--blue); }
        .peg-miss { background: #334155; }

        .slots {
            display: flex;
            justify-content: center;
            gap: 14px;
            margin-bottom: 18px;
        }

        .slot {
            width: 58px;
            height: 58px;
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

        .slot.c-blue { background: var(--blue); border: 2px solid #93c5fd; box-shadow: 0 0 18px rgba(59,130,246,0.5); }
        .slot.c-green { background: var(--green); border: 2px solid #6ee7b7; box-shadow: 0 0 18px rgba(16,185,129,0.5); }
        .slot.c-red { background: var(--red); border: 2px solid #fca5a5; box-shadow: 0 0 18px rgba(239,68,68,0.5); }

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
        .pick-btn:hover { filter: brightness(1.15); }
        .pick-btn:active { transform: scale(0.95); }
        .pick-blue { background: linear-gradient(135deg, #3b82f6, #1d4ed8); }
        .pick-green { background: linear-gradient(135deg, #10b981, #047857); }
        .pick-red { background: linear-gradient(135deg, #ef4444, #b91c1c); }

        .action-row {
            display: grid;
            grid-template-columns: 1fr 2fr;
            gap: 10px;
        }

        .btn-sec, .btn-primary {
            border: none;
            border-radius: 12px;
            padding: 12px;
            font-weight: 700;
            font-size: 0.95rem;
            cursor: pointer;
            color: white;
        }
        .btn-sec { background: rgba(255,255,255,0.1); }
        .btn-primary {
            background: linear-gradient(135deg, #8b5cf6, #ec4899);
            box-shadow: 0 4px 15px rgba(139, 92, 246, 0.4);
        }
        .btn-primary:disabled { opacity: 0.4; cursor: not-allowed; box-shadow: none; }

        .history {
            margin-top: 16px;
            display: flex;
            flex-direction: column;
            gap: 8px;
            max-height: 180px;
            overflow-y: auto;
        }

        .history-row {
            display: flex;
            justify-content: space-between;
            align-items: center;
            background: rgba(0, 0, 0, 0.25);
            padding: 8px 14px;
            border-radius: 10px;
            font-size: 0.85rem;
        }
        .mini-dots { display: flex; gap: 6px; }
        .mini-color { width: 16px; height: 16px; border-radius: 50%; }
        .mc-blue { background: var(--blue); }
        .mc-green { background: var(--green); }
        .mc-red { background: var(--red); }

        /* Footer */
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
        footer p { margin: 4px 0; font-size: 0.88rem; color: var(--text-muted); }
        footer p.title-dept { color: var(--text-main); font-weight: 600; font-size: 0.95rem; }
        footer hr { width: 100%; max-width: 260px; border: none; border-top: 1px solid var(--card-border); margin: 12px 0; }
        footer a { color: #38bdf8; text-decoration: none; }
        footer svg { width: 130px; height: auto; margin: 8px 0 2px 0; opacity: 0.9; }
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

    <!-- MASTERMIND GAME PANEL -->
    <main id="gamePanel" class="panel active">
        <div class="game-card">
            <div class="game-header">
                <span>Attempts: <strong id="attemptsCount">0</strong> / 6</span>
                <button id="newGameBtn" class="btn-sec" style="padding:6px 12px;font-size:0.8rem;">New Code</button>
            </div>

            <div id="gameStatus" class="game-status">Crack the 3-color code!</div>

            <div class="legend">
                <span><i class="peg-dot peg-exact"></i> Exact</span>
                <span><i class="peg-dot peg-misplaced"></i> Wrong spot</span>
                <span><i class="peg-dot peg-miss"></i> Miss</span>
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
                <button id="submitBtn" class="btn-primary" disabled>Check Code</button>
            </div>

            <div class="history" id="historyList"></div>
        </div>
    </main>

    <!-- ORIGINAL LED CONTROL PANEL -->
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
        <svg version="1.1" id="Ebene_1" xmlns="http://www.w3.org/2000/svg" viewBox="410 110 528 105" xml:space="preserve">
            <g>
                <path fill="#ffffff" d="M416.947,118.676h14.975v37.952h35.499v-37.952h14.975v90.362h-14.975v-38.469h-35.499v38.469h-14.975V118.676z"/>
                <path fill="#ffffff" d="M519.96,132.617h-23.754v-13.941h62.48v13.941h-23.754v76.421H519.96V132.617z"/>
                <path fill="#ffffff" d="M572.755,118.676h32.273c9.811,0,18.072,2.71,23.107,7.745c4,4.002,6.066,9.036,6.066,15.232v0.387c0,11.103-6.455,16.911-13.297,20.268c9.941,3.485,17.17,9.424,17.17,21.558v0.517c0,15.878-12.91,24.656-32.145,24.656h-33.176V118.676z M619.227,144.105c0-7.616-5.551-12.005-15.232-12.005h-16.523v25.043h15.619c9.812,0,16.137-4.389,16.137-12.779V144.105z M605.673,169.795h-18.201v25.818h18.848c10.326,0,16.781-4.519,16.781-12.78v-0.259C623.1,174.7,617.034,169.795,605.673,169.795z"/>
                <path fill="#ffffff" d="M653.048,118.676h14.975v76.55h38.727v13.812h-53.701V118.676z"/>
                <path fill="#ffffff" d="M718.237,186.447V140.62h14.586v41.696c0,9.553,4.52,14.846,12.135,14.846c7.617,0,12.91-5.68,12.91-15.104V140.62h14.715v68.418h-14.715v-9.939c-3.873,6.066-9.295,11.23-18.59,11.23C725.981,210.329,718.237,201.164,718.237,186.447z"/>
                <path fill="#ffffff" d="M781.36,118.676h16.266l22.203,68.288l22.203-68.288h15.748l-31.238,90.879h-13.812L781.36,118.676z"/>
                <path fill="#ffffff" d="M884.503,118.159h14.459l33.176,90.879h-15.621l-7.486-21.3h-35.113l-7.486,21.3h-15.104L884.503,118.159z M904.384,174.442l-12.91-36.274l-12.908,36.274H904.384z"/>
            </g>
        </svg>
        <hr>
        <p>Coding &amp; Software Design</p>
        <p>Smart Devices &amp; Digital Communication</p>
        <p>&#10161; <a href="http://www.htl-salzburg.ac.at" target="_blank">www.htl-salzburg.ac.at</a></p>
    </footer>

    <script>
        // --- TAB SWITCHING ---
        document.querySelectorAll('.tab').forEach(tab => {
            tab.addEventListener('click', () => {
                document.querySelectorAll('.tab, .panel').forEach(el => el.classList.remove('active'));
                tab.classList.add('active');
                document.getElementById(tab.dataset.tab).classList.add('active');
            });
        });

        // --- ORIGINAL LED CONTROL ---
        ['led0', 'led1', 'led2'].forEach(id => {
            const btn = document.getElementById(id);
            btn.addEventListener('click', () => {
                fetch('/' + id)
                    .then(r => r.json())
                    .then(data => btn.classList.toggle('activeState', Boolean(data[id])))
                    .catch(() => btn.classList.toggle('activeState'));
            });
        });
        document.getElementById('blinkBtn').addEventListener('click', () => {
            fetch('/blink').catch(() => {});
        });

        // --- MASTERMIND GAME LOGIC ---
        const COLORS = ['blue', 'green', 'red'];
        const LED_MAP = { blue: '/led0', green: '/led1', red: '/led2' };
        const MAX_ATTEMPTS = 6;

        let secret = [];
        let guess = [null, null, null];
        let attempts = 0;
        let gameOver = false;

        const slots = document.querySelectorAll('.slot');
        const submitBtn = document.getElementById('submitBtn');
        const statusEl = document.getElementById('gameStatus');
        const attemptsEl = document.getElementById('attemptsCount');
        const historyList = document.getElementById('historyList');

        function sleep(ms) { return new Promise(r => setTimeout(r, ms)); }

        async function pulseLed(endpoint, times = 1) {
            for (let i = 0; i < times; i++) {
                try {
                    await fetch(endpoint); // ON
                    await sleep(220);
                    await fetch(endpoint); // OFF
                    await sleep(160);
                } catch (e) {
                    // Fail silently when testing UI offline without the SmartBox
                }
            }
        }

        function startNewGame() {
            secret = Array.from({ length: 3 }, () => COLORS[Math.floor(Math.random() * COLORS.length)]);
            guess = [null, null, null];
            attempts = 0;
            gameOver = false;
            attemptsEl.textContent = '0';
            historyList.innerHTML = '';
            statusEl.textContent = 'Crack the 3-color code!';
            statusEl.style.color = '#f8fafc';
            renderSlots();
        }

        function renderSlots() {
            slots.forEach((slot, i) => {
                slot.className = 'slot' + (guess[i] ? ` c-${guess[i]}` : '');
                slot.textContent = guess[i] ? '' : (i + 1);
            });
            submitBtn.disabled = gameOver || guess.includes(null);
        }

        // Click a color to fill the first empty slot
        document.querySelectorAll('.pick-btn').forEach(btn => {
            btn.addEventListener('click', () => {
                if (gameOver) return;
                const emptyIdx = guess.indexOf(null);
                if (emptyIdx !== -1) {
                    guess[emptyIdx] = btn.dataset.color;
                    renderSlots();
                }
            });
        });

        // Click a slot to clear just that slot
        slots.forEach(slot => {
            slot.addEventListener('click', () => {
                if (gameOver) return;
                guess[Number(slot.dataset.idx)] = null;
                renderSlots();
            });
        });

        document.getElementById('clearBtn').addEventListener('click', () => {
            if (gameOver) return;
            guess = [null, null, null];
            renderSlots();
        });

        document.getElementById('newGameBtn').addEventListener('click', startNewGame);

        submitBtn.addEventListener('click', async () => {
            if (gameOver || guess.includes(null)) return;

            // Calculate exact & misplaced matches
            let exact = 0, misplaced = 0;
            const sCopy = [...secret];
            const gCopy = [...guess];

            for (let i = 0; i < 3; i++) {
                if (gCopy[i] === sCopy[i]) {
                    exact++;
                    sCopy[i] = gCopy[i] = null;
                }
            }
            for (let i = 0; i < 3; i++) {
                if (gCopy[i] !== null) {
                    const idx = sCopy.indexOf(gCopy[i]);
                    if (idx !== -1) {
                        misplaced++;
                        sCopy[idx] = null;
                    }
                }
            }

            attempts++;
            attemptsEl.textContent = attempts;

            // Add row to history
            const row = document.createElement('div');
            row.className = 'history-row';
            const pegs = [
                ...Array(exact).fill('peg-exact'),
                ...Array(misplaced).fill('peg-misplaced'),
                ...Array(3 - exact - misplaced).fill('peg-miss')
            ];
            row.innerHTML = `
                <div class="mini-dots">${guess.map(c => `<span class="mini-color mc-${c}"></span>`).join('')}</div>
                <div class="mini-dots">${pegs.map(p => `<span class="peg-dot ${p}"></span>`).join('')}</div>
            `;
            historyList.prepend(row);

            if (exact === 3) {
                gameOver = true;
                statusEl.textContent = `🎉 Cracked in ${attempts} tries!`;
                statusEl.style.color = '#34d399';
                fetch('/blink').catch(() => {}); // Victory Rainbow Blink!
            } else if (attempts >= MAX_ATTEMPTS) {
                gameOver = true;
                statusEl.textContent = `Out of tries! Code was: ${secret.join(' - ')}`;
                statusEl.style.color = '#f87171';
                pulseLed(LED_MAP.red, 3);
            } else {
                statusEl.textContent = `${exact} exact, ${misplaced} wrong spot`;
                // Trigger SmartBox LED feedback
                submitBtn.disabled = true;
                if (exact === 0 && misplaced === 0) {
                    await pulseLed(LED_MAP.red, 1);
                } else {
                    if (exact > 0) await pulseLed(LED_MAP.green, exact);
                    if (misplaced > 0) await pulseLed(LED_MAP.blue, misplaced);
                }
            }

            guess = [null, null, null];
            renderSlots();
        });

        startNewGame();
    </script>
</body>

</html>
)rawliteral";

#endif