#ifndef CALIBRATION_UI_H
#define CALIBRATION_UI_H

#include <Arduino.h>

// ==========================================
// CALIBRATION WEB UI - Step-Based Flow
// ==========================================
// Quy trình: CENTER → MIN → MAX → DONE

const char CALIBRATION_PAGE[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="vi">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Calibration - Robot 17-DOF</title>
    <style>
        :root {
            --bg: #0f0f1a;
            --card: #1a1a2e;
            --accent: #00d9ff;
            --text: #eaeaea;
            --dim: #8892a0;
            --success: #00d9a5;
            --warning: #ffc107;
            --danger: #ff4757;
        }
        * { box-sizing: border-box; margin: 0; padding: 0; }
        body {
            font-family: 'Segoe UI', sans-serif;
            background: var(--bg);
            color: var(--text);
            min-height: 100vh;
            padding: 16px;
        }
        
        /* Header */
        .header { text-align: center; margin-bottom: 20px; }
        h1 { font-size: 1.6em; color: var(--accent); margin-bottom: 4px; }
        .servo-name { color: var(--success); font-size: 1.1em; }
        
        /* Step Indicator */
        .step-indicator {
            background: linear-gradient(135deg, #1a1a2e, #16213e);
            border: 1px solid #2d3a4a;
            border-radius: 10px;
            padding: 16px;
            margin-bottom: 20px;
            text-align: center;
        }
        .step-title { font-size: 1.2em; font-weight: bold; margin-bottom: 6px; }
        .step-desc { color: var(--dim); font-size: 0.9em; }
        .step-dots {
            display: flex;
            justify-content: center;
            gap: 8px;
            margin-top: 12px;
        }
        .step-dot {
            width: 12px; height: 12px;
            border-radius: 50%;
            background: var(--dim);
        }
        .step-dot.active { background: var(--accent); }
        .step-dot.done { background: var(--success); }
        
        /* Pulse Display */
        .pulse-panel {
            background: var(--card);
            border-radius: 12px;
            padding: 20px;
            text-align: center;
            margin-bottom: 20px;
        }
        .pulse-value {
            font-size: 3.5em;
            font-weight: bold;
            font-family: 'Consolas', monospace;
            margin: 12px 0;
            transition: color 0.2s;
        }
        .pulse-value.safe { color: var(--success); }
        .pulse-value.warning { color: var(--warning); }
        .pulse-value.danger { color: var(--danger); }
        .pulse-unit { font-size: 0.3em; color: var(--dim); }
        .pulse-warning {
            font-size: 0.85em;
            padding: 6px 12px;
            border-radius: 4px;
            display: inline-block;
            margin-top: 8px;
        }
        .pulse-warning.warning { background: rgba(255,193,7,0.15); color: var(--warning); }
        .pulse-warning.danger { background: rgba(255,71,87,0.15); color: var(--danger); }
        
        /* Adjustment Buttons */
        .btn-row {
            display: flex;
            justify-content: center;
            gap: 6px;
            margin: 12px 0;
            flex-wrap: wrap;
        }
        .adj-btn {
            background: var(--card);
            border: 1px solid var(--dim);
            color: var(--text);
            padding: 12px 18px;
            border-radius: 6px;
            cursor: pointer;
            font-size: 1em;
            font-weight: bold;
            transition: all 0.15s;
        }
        .adj-btn:hover { background: #2d3a4a; border-color: var(--text); }
        .adj-btn:active { transform: scale(0.95); }
        .adj-btn.neg { color: var(--warning); }
        .adj-btn.pos { color: var(--success); }
        
        /* Set Button */
        .set-btn {
            display: block;
            width: 100%;
            max-width: 280px;
            margin: 16px auto;
            padding: 14px;
            border: none;
            border-radius: 8px;
            font-size: 1.1em;
            font-weight: bold;
            cursor: pointer;
            transition: all 0.2s;
        }
        .set-btn.center { background: var(--accent); color: white; }
        .set-btn.min { background: #3498db; color: white; }
        .set-btn.max { background: #9b59b6; color: white; }
        .set-btn:hover { filter: brightness(1.1); transform: translateY(-2px); }
        .set-btn:disabled { background: var(--dim); cursor: not-allowed; transform: none; }
        
        /* Result Panel */
        .result-panel {
            background: linear-gradient(135deg, #16213e, #1a1a2e);
            border: 1px solid #2d3a4a;
            border-radius: 10px;
            padding: 16px;
            margin-bottom: 20px;
        }
        .result-title {
            font-size: 0.85em;
            color: var(--dim);
            text-transform: uppercase;
            letter-spacing: 1px;
            margin-bottom: 12px;
        }
        .result-row {
            display: flex;
            justify-content: space-between;
            padding: 8px 0;
            border-bottom: 1px solid #2d3a4a;
        }
        .result-row:last-child { border-bottom: none; }
        .result-label { color: var(--dim); }
        .result-value { font-family: monospace; font-weight: bold; }
        .result-value.set { color: var(--success); }
        .result-value.unset { color: var(--dim); }
        
        /* Servo Grid */
        .servo-section {
            background: var(--card);
            border-radius: 10px;
            padding: 16px;
            margin-bottom: 20px;
        }
        .servo-grid {
            display: grid;
            grid-template-columns: repeat(6, 1fr);
            gap: 6px;
        }
        .servo-btn {
            background: #2d3a4a;
            border: 2px solid transparent;
            color: var(--text);
            padding: 10px 4px;
            border-radius: 6px;
            cursor: pointer;
            font-size: 0.8em;
            text-align: center;
            transition: all 0.15s;
        }
        .servo-btn:hover { border-color: var(--accent); }
        .servo-btn.active { background: var(--accent); border-color: var(--accent); }
        .servo-btn .id { font-weight: bold; font-size: 1.1em; }
        .servo-btn .name { font-size: 0.7em; color: var(--dim); margin-top: 2px; }
        
        /* Exit Button */
        .exit-btn {
            display: block;
            width: 100%;
            max-width: 300px;
            margin: 0 auto;
            background: transparent;
            border: 2px solid var(--accent);
            color: var(--accent);
            padding: 12px;
            border-radius: 8px;
            cursor: pointer;
            font-size: 1em;
            font-weight: bold;
        }
        .exit-btn:hover { background: var(--accent); color: var(--bg); }
        
        /* Status */
        .status { text-align: center; margin-top: 16px; font-size: 0.85em; color: var(--dim); }
        .status.connected { color: var(--success); }
        
        /* Done Panel */
        .done-panel {
            background: linear-gradient(135deg, #00d9a520, #1a1a2e);
            border: 2px solid var(--success);
            border-radius: 12px;
            padding: 20px;
            text-align: center;
            margin-bottom: 20px;
        }
        .done-panel h3 { color: var(--success); margin-bottom: 12px; }
        .done-code {
            background: #0f0f1a;
            border-radius: 6px;
            padding: 12px;
            font-family: monospace;
            font-size: 0.9em;
            text-align: left;
            white-space: pre;
            overflow-x: auto;
        }
        .copy-btn {
            margin-top: 12px;
            padding: 8px 20px;
            background: var(--success);
            border: none;
            border-radius: 6px;
            color: var(--bg);
            font-weight: bold;
            cursor: pointer;
        }
    </style>
</head>
<body>
    <div class="header">
        <h1>🔧 Calibration Mode</h1>
        <div class="servo-name" id="servoName">Chọn servo để bắt đầu</div>
    </div>
    
    <!-- Step Indicator -->
    <div class="step-indicator" id="stepIndicator">
        <div class="step-title" id="stepTitle">Chọn Servo</div>
        <div class="step-desc" id="stepDesc">Chọn servo từ danh sách bên dưới để bắt đầu calibration</div>
    </div>
    
    <!-- Pulse Display -->
    <div class="pulse-panel" id="pulsePanel">
        <div>Pulse hiện tại</div>
        <div class="pulse-value safe" id="pulseValue">1500<span class="pulse-unit">us</span></div>
        <div class="pulse-warning" id="pulseWarning" style="display:none"></div>
        
        <div class="btn-row">
            <button class="adj-btn neg" onclick="adj(-10)">-10</button>
            <button class="adj-btn neg" onclick="adj(-5)">-5</button>
            <button class="adj-btn neg" onclick="adj(-1)">-1</button>
            <button class="adj-btn pos" onclick="adj(+1)">+1</button>
            <button class="adj-btn pos" onclick="adj(+5)">+5</button>
            <button class="adj-btn pos" onclick="adj(+10)">+10</button>
        </div>
        
        <button class="set-btn center" id="setBtn" onclick="setCurrentStep()" disabled>Chọn servo trước</button>
    </div>
    
    <!-- Result Panel -->
    <div class="result-panel" id="resultPanel">
        <div class="result-title">Kết quả Calibration</div>
        <div class="result-row">
            <span class="result-label">CENTER PULSE</span>
            <span class="result-value unset" id="resCenter">---</span>
        </div>
    </div>
    
    <!-- Done Panel (hidden by default) -->
    <div class="done-panel" id="donePanel" style="display:none">
        <h3>✅ Calibration Hoàn Tất!</h3>
        <div class="done-code" id="doneCode"></div>
        <button class="copy-btn" onclick="copyResult()">📋 Copy</button>
    </div>
    
    <!-- Servo Selector -->
    <div class="servo-section">
        <div class="servo-grid" id="servoGrid"></div>
    </div>
    
    <button class="exit-btn" onclick="exitCalib()">← Thoát Calibration Mode</button>
    <div class="status" id="status">Đang kết nối...</div>
    
    <script>
        // Servo names - Theo báo cáo đồ án
        const SERVO_NAMES = [
            'Đầu (Cổ)',                                       // 0
            'Bả vai T', 'Vai T', 'Khuỷu tay T',               // 1, 2, 3
            'Bả vai P', 'Vai P', 'Khuỷu tay P',               // 4, 5, 6
            'Hông ngang T', 'Đùi dọc T', 'Đầu gối T', 'Cổ chân dọc T', 'Cổ chân ngang T', // 7, 8, 9, 10, 11
            'Hông ngang P', 'Đùi dọc P', 'Đầu gối P', 'Cổ chân dọc P', 'Cổ chân ngang P'  // 12, 13, 14, 15, 16
        ];
        
        // Calibration steps - Chỉ CENTER
        const Step = { IDLE: 0, CENTER: 1, DONE: 2 };
        const STEP_INFO = {
            [Step.IDLE]: { title: 'Chọn Servo', desc: 'Chọn servo từ danh sách bên dưới', btn: 'Chọn servo trước', btnClass: 'center' },
            [Step.CENTER]: { title: 'SET CENTER', desc: 'Xoay servo về vị trí trung tâm (90°)', btn: '✓ Lưu CENTER', btnClass: 'center' },
            [Step.DONE]: { title: '✅ Hoàn tất!', desc: 'Kết quả đã sẵn sàng để copy', btn: 'Calibrate servo khác', btnClass: 'center' }
        };
        
        // State
        let ws = null;
        let currentPulse = 1500;
        let selectedServo = -1;
        let currentStep = Step.IDLE;
        let result = { center: null };
        
        // Init
        document.addEventListener('DOMContentLoaded', () => {
            initServoGrid();
            initWebSocket();
            updateUI();
        });
        
        function initServoGrid() {
            const grid = document.getElementById('servoGrid');
            for (let i = 0; i < 17; i++) {
                const btn = document.createElement('button');
                btn.className = 'servo-btn';
                btn.innerHTML = `<div class="id">${i}</div><div class="name">${SERVO_NAMES[i]}</div>`;
                btn.onclick = () => selectServo(i);
                grid.appendChild(btn);
            }
        }
        
        function initWebSocket() {
            ws = new WebSocket(`ws://${location.hostname}/ws_calib`);
            ws.onopen = () => {
                document.getElementById('status').textContent = 'Đã kết nối ✓';
                document.getElementById('status').className = 'status connected';
            };
            ws.onclose = () => {
                document.getElementById('status').textContent = 'Mất kết nối...';
                document.getElementById('status').className = 'status';
                setTimeout(initWebSocket, 2000);
            };
            ws.onmessage = (e) => {
                const d = JSON.parse(e.data);
                if (d.pulse !== undefined) {
                    currentPulse = d.pulse;
                    updatePulseDisplay();
                }
            };
        }
        
        function selectServo(id) {
            selectedServo = id;
            currentStep = Step.CENTER;
            result = { center: null };
            
            // Update servo buttons
            document.querySelectorAll('.servo-btn').forEach((b, i) => {
                b.classList.toggle('active', i === id);
            });
            
            // Send to server
            if (ws && ws.readyState === 1) {
                ws.send(JSON.stringify({ action: 'select', servo: id }));
            }
            
            updateUI();
        }
        
        function adj(delta) {
            if (ws && ws.readyState === 1) {
                ws.send(JSON.stringify({ action: 'adjust', delta }));
            }
        }
        
        function setCurrentStep() {
            if (currentStep === Step.DONE) {
                // Calibrate another servo
                currentStep = Step.IDLE;
                selectedServo = -1;
                result = { center: null };
                document.querySelectorAll('.servo-btn').forEach(b => b.classList.remove('active'));
                updateUI();
                return;
            }
            
            if (currentStep === Step.CENTER) {
                result.center = currentPulse;
                currentStep = Step.DONE;
            }
            
            updateUI();
        }
        
        function updateUI() {
            const info = STEP_INFO[currentStep];
            
            // Step indicator
            document.getElementById('stepTitle').textContent = info.title;
            document.getElementById('stepDesc').textContent = info.desc;
            
            // Servo name
            document.getElementById('servoName').textContent = 
                selectedServo >= 0 ? `Servo ${selectedServo} - ${SERVO_NAMES[selectedServo]}` : 'Chọn servo để bắt đầu';
            
            // Set button
            const btn = document.getElementById('setBtn');
            btn.textContent = info.btn;
            btn.className = 'set-btn ' + info.btnClass;
            btn.disabled = currentStep === Step.IDLE;
            
            // Result panel
            document.getElementById('resCenter').textContent = result.center ? result.center + ' us' : '---';
            document.getElementById('resCenter').className = 'result-value ' + (result.center ? 'set' : 'unset');
            
            // Done panel
            const donePanel = document.getElementById('donePanel');
            if (currentStep === Step.DONE) {
                donePanel.style.display = 'block';
                document.getElementById('doneCode').textContent = 
`// Servo ${selectedServo} - ${SERVO_NAMES[selectedServo]}
// CENTER_PULSE = ${result.center} us`;
            } else {
                donePanel.style.display = 'none';
            }
            
            updatePulseDisplay();
        }
        
        function updatePulseDisplay() {
            const el = document.getElementById('pulseValue');
            const warn = document.getElementById('pulseWarning');
            
            el.innerHTML = currentPulse + '<span class="pulse-unit">us</span>';
            
            // Safety check
            if (currentPulse < 450 || currentPulse > 2550) {
                el.className = 'pulse-value danger';
                warn.textContent = '⚠️ NGUY HIỂM - Có thể hỏng servo!';
                warn.className = 'pulse-warning danger';
                warn.style.display = 'inline-block';
            } else if (currentPulse < 500 || currentPulse > 2500) {
                el.className = 'pulse-value warning';
                warn.textContent = '⚠️ Gần giới hạn an toàn';
                warn.className = 'pulse-warning warning';
                warn.style.display = 'inline-block';
            } else {
                el.className = 'pulse-value safe';
                warn.style.display = 'none';
            }
        }
        
        function copyResult() {
            const code = document.getElementById('doneCode').textContent;
            navigator.clipboard.writeText(code).then(() => {
                alert('Đã copy!');
            });
        }
        
        function exitCalib() {
            if (ws && ws.readyState === 1) {
                ws.send(JSON.stringify({ action: 'exit' }));
            }
            setTimeout(() => location.href = '/', 500);
        }
    </script>
</body>
</html>
)=====";

#endif
