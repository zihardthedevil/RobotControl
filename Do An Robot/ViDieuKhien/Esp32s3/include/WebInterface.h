#ifndef WEB_INTERFACE_H
#define WEB_INTERFACE_H

#include <Arduino.h>

const char PAGE_MAIN[] PROGMEM = R"=====(
<!DOCTYPE html>
<html lang="vi">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Điều Khiển Robot 17-DOF</title>
    <style>
        :root {
            --bg-color: #0f0f1a;
            --card-bg: #1a1a2e;
            --accent: #00d9ff;
            --accent-hover: #00b8d4;
            --text: #eaeaea;
            --text-dim: #8892a0;
            --border: #2d3a4a;
            --shadow: rgba(0, 0, 0, 0.3);
        }
        * {
            box-sizing: border-box;
        }
        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, 'Helvetica Neue', Arial, sans-serif;
            background-color: var(--bg-color);
            color: var(--text);
            margin: 0;
            padding: 20px;
            min-height: 100vh;
        }
        .header {
            text-align: center;
            margin-bottom: 30px;
        }
        h1 {
            color: var(--text);
            margin: 0;
            font-size: 2em;
            font-weight: 600;
            letter-spacing: -0.5px;
        }
        .status {
            margin-top: 8px;
            color: var(--text-dim);
            font-size: 0.9em;
        }
        .container {
            max-width: 1400px;
            margin: 0 auto;
            display: grid;
            grid-template-columns: 1fr 350px;
            gap: 24px;
        }
        @media (max-width: 1024px) {
            .container { grid-template-columns: 1fr; }
        }
        
        .panel {
            background: var(--card-bg);
            padding: 24px;
            border-radius: 12px;
            box-shadow: 0 2px 8px var(--shadow);
            border: 1px solid var(--border);
        }
        
        /* Mode Selector */
        .mode-selector {
            display: flex;
            gap: 8px;
            margin-bottom: 24px;
            padding: 4px;
            background: var(--bg-color);
            border-radius: 8px;
        }
        .mode-btn {
            flex: 1;
            background: transparent;
            border: none;
            color: var(--text-dim);
            padding: 10px 20px;
            border-radius: 6px;
            cursor: pointer;
            font-weight: 500;
            transition: all 0.2s;
            font-size: 0.9em;
        }
        .mode-btn:hover {
            background: rgba(74, 144, 226, 0.1);
            color: var(--accent);
        }
        .mode-btn.active {
            background: var(--accent);
            color: white;
        }
        
        /* Pose Buttons */
        .poses {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(110px, 1fr));
            gap: 10px;
            margin-bottom: 24px;
        }
        
        .pose-btn {
            background: #2d3a4a;
            border: 2px solid var(--border);
            color: var(--text);
            padding: 14px 10px;
            border-radius: 8px;
            cursor: pointer;
            font-weight: 500;
            transition: all 0.2s;
            font-size: 0.85em;
        }
        .pose-btn:hover {
            border-color: var(--accent);
            background: #3d4a5a;
            transform: translateY(-1px);
            box-shadow: 0 4px 12px var(--shadow);
        }
        .pose-btn.active {
            background: var(--accent);
            color: #0f0f1a;
            border-color: var(--accent);
        }
        
        /* Settings */
        .settings {
            display: flex;
            align-items: center;
            justify-content: center;
            gap: 12px;
            margin-bottom: 24px;
            padding: 16px;
            background: var(--bg-color);
            border-radius: 8px;
        }
        .settings label {
            color: var(--text-dim);
            font-size: 0.9em;
            font-weight: 500;
        }
        .settings input[type=number] {
            width: 80px;
            background: white;
            color: var(--text);
            border: 1px solid var(--border);
            padding: 8px 12px;
            border-radius: 6px;
            font-size: 0.95em;
            text-align: center;
        }
        .settings input[type=number]:focus {
            outline: none;
            border-color: var(--accent);
        }
        
        /* Sliders */
        .sliders-grid {
            display: grid;
            grid-template-columns: repeat(auto-fill, minmax(300px, 1fr));
            gap: 16px;
            opacity: 1;
            transition: opacity 0.2s;
        }
        .sliders-grid.disabled {
            opacity: 0.4;
            pointer-events: none;
        }
        
        .slider-group {
            background: var(--bg-color);
            padding: 16px;
            border-radius: 8px;
            border: 1px solid var(--border);
        }
        .slider-group h3 {
            margin: 0 0 12px 0;
            font-size: 0.85em;
            color: var(--text);
            font-weight: 600;
            text-transform: uppercase;
            letter-spacing: 0.5px;
        }
        
        .control-row {
            display: flex;
            align-items: center;
            margin-bottom: 10px;
        }
        .label {
            width: 100px;
            font-size: 0.85em;
            color: var(--text-dim);
        }
        input[type=range] {
            flex-grow: 1;
            margin: 0 12px;
            height: 4px;
            background: var(--border);
            border-radius: 2px;
            outline: none;
            -webkit-appearance: none;
        }
        input[type=range]::-webkit-slider-thumb {
            -webkit-appearance: none;
            appearance: none;
            width: 16px;
            height: 16px;
            background: var(--accent);
            cursor: pointer;
            border-radius: 50%;
            transition: all 0.2s;
        }
        input[type=range]::-webkit-slider-thumb:hover {
            transform: scale(1.15);
            background: var(--accent-hover);
        }
        input[type=range]::-moz-range-thumb {
            width: 16px;
            height: 16px;
            background: var(--accent);
            cursor: pointer;
            border-radius: 50%;
            border: none;
        }
        .val-disp {
            width: 35px;
            text-align: right;
            font-size: 0.85em;
            color: var(--text);
            font-weight: 600;
        }
        
        /* Visualization */
        .visual-box {
            background: var(--card-bg);
            border-radius: 12px;
            border: 1px solid var(--border);
            display: flex;
            flex-direction: column;
            align-items: center;
            justify-content: center;
            min-height: 500px;
            position: relative;
            box-shadow: 0 2px 8px var(--shadow);
        }
        
        .robot {
            position: relative;
            width: 120px;
            height: 220px;
            transition: all 0.5s ease;
        }
        .head {
            width: 45px; height: 45px;
            background: #4a5568;
            border-radius: 50%;
            position: absolute;
            top: 0; left: 37px;
            border: 3px solid #00d9ff;
            transition: all 0.5s;
        }
        .body {
            width: 70px; height: 90px;
            background: linear-gradient(135deg, #00d9ff, #00b8d4);
            position: absolute;
            top: 50px; left: 25px;
            border-radius: 8px;
            border: 3px solid #00d9ff;
            transition: all 0.5s;
        }
        .arm {
            width: 16px; height: 80px;
            background: #4a5568;
            position: absolute;
            top: 50px;
            transform-origin: top center;
            border-radius: 8px;
            border: 2px solid #00d9ff;
            transition: all 0.5s;
        }
        .arm.left { left: 5px; }
        .arm.right { right: 5px; }
        
        .leg {
            width: 20px; height: 90px;
            background: #4a5568;
            position: absolute;
            top: 125px;
            transform-origin: top center;
            border-radius: 10px;
            border: 2px solid #00d9ff;
            transition: all 0.5s;
        }
        .leg.left { left: 30px; }
        .leg.right { right: 30px; }
        
        /* Pose animations */
        .robot.squat .leg { height: 65px; }
        .robot.squat .body { top: 75px; }
        .robot.squat .head { top: 25px; }
        
        .robot.hello .arm.right {
            transform: rotate(-140deg);
        }
        
        .robot.respect .body {
            transform: rotate(25deg);
            transform-origin: bottom center;
        }
        .robot.respect .head {
            top: 15px;
            left: 50px;
        }
        
        .robot.relax .arm {
            transform: rotate(20deg);
        }
        .robot.relax .arm.right {
            transform: rotate(-20deg);
        }
        
        .status-display {
            margin-top: 30px;
            padding: 16px 24px;
            background: var(--bg-color);
            border-radius: 8px;
            border: 1px solid var(--border);
        }
        .status-display .label {
            color: var(--text-dim);
            font-size: 0.75em;
            text-transform: uppercase;
            letter-spacing: 0.5px;
            font-weight: 600;
        }
        .status-display .value {
            color: var(--accent);
            font-size: 1em;
            font-weight: 600;
            margin-top: 6px;
        }
        
        /* Lock notice */
        .lock-notice {
            text-align: center;
            padding: 16px;
            color: var(--text-dim);
            font-size: 0.9em;
            background: var(--bg-color);
            border-radius: 8px;
            border: 1px dashed var(--border);
            display: none;
        }
        .lock-notice.show {
            display: block;
        }
    </style>
</head>
<body>
    <div class="header">
        <h1>🤖 Điều Khiển Robot 17-DOF</h1>
        <div class="status">Hệ thống điều khiển từ xa</div>
    </div>
    
    <div class="container">
        <!-- Control Panel -->
        <div class="panel">
            <!-- Mode Selector -->
            <div class="mode-selector">
                <button class="mode-btn active" onclick="setMode('preset')">Tư thế mẫu</button>
                <button class="mode-btn" onclick="setMode('custom')">Tùy chỉnh</button>
            </div>
            
            <!-- Poses -->
            <div id="pose-section">
                <div class="poses">
                    <button class="pose-btn" onclick="sendPose('stand')">⬆️ Đứng</button>
                    <button class="pose-btn" onclick="sendPose('squat')">⬇️ Hạ thấp</button>
                    <button class="pose-btn" onclick="sendPose('hello')">👋 Vẫy tay</button>
                    <button class="pose-btn" onclick="sendPose('respect')">🙇 Cúi chào</button>
                    <button class="pose-btn" onclick="sendPose('relax')">😌 Nghỉ</button>
                </div>
            </div>
            

            
            <!-- Lock Notice -->
            <div class="lock-notice" id="lock-notice">
                🔒 Chọn chế độ "Tùy chỉnh" để điều chỉnh từng khớp
            </div>
            
            <!-- Sliders -->
            <div class="sliders-grid disabled" id="sliders-container">
                <!-- Đầu -->
                <div class="slider-group">
                    <h3>Đầu</h3>
                    <div class="control-row">
                        <span class="label">Xoay (0)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(0, this.value)">
                        <span class="val-disp" id="val0">90</span>
                    </div>
                </div>
                
                <!-- Tay Trái -->
                <div class="slider-group">
                    <h3>Tay Trái</h3>
                    <div class="control-row">
                        <span class="label">Bả vai (1)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(1, this.value)">
                        <span class="val-disp" id="val1">90</span>
                    </div>
                    <div class="control-row">
                        <span class="label">Vai (2)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(2, this.value)">
                        <span class="val-disp" id="val2">90</span>
                    </div>
                    <div class="control-row">
                        <span class="label">Khuỷu tay (3)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(3, this.value)">
                        <span class="val-disp" id="val3">90</span>
                    </div>
                </div>
                
                <!-- Tay Phải -->
                <div class="slider-group">
                    <h3>Tay Phải</h3>
                    <div class="control-row">
                        <span class="label">Bả vai (4)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(4, this.value)">
                        <span class="val-disp" id="val4">90</span>
                    </div>
                    <div class="control-row">
                        <span class="label">Vai (5)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(5, this.value)">
                        <span class="val-disp" id="val5">90</span>
                    </div>
                    <div class="control-row">
                        <span class="label">Khuỷu tay (6)</span>
                        <input type="range" min="0" max="180" value="90" oninput="updateServo(6, this.value)">
                        <span class="val-disp" id="val6">90</span>
                    </div>
                </div>
                
                <!-- Chân Trái -->
                <div class="slider-group">
                    <h3>Chân Trái</h3>
                    <div class="control-row"><span class="label">Hông ngang (7)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(7, this.value)"><span class="val-disp" id="val7">90</span></div>
                    <div class="control-row"><span class="label">Đùi dọc (8)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(8, this.value)"><span class="val-disp" id="val8">90</span></div>
                    <div class="control-row"><span class="label">Đầu gối (9)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(9, this.value)"><span class="val-disp" id="val9">90</span></div>
                    <div class="control-row"><span class="label">Cổ chân dọc (10)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(10, this.value)"><span class="val-disp" id="val10">90</span></div>
                    <div class="control-row"><span class="label">Cổ chân ngang (11)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(11, this.value)"><span class="val-disp" id="val11">90</span></div>
                </div>

                <!-- Chân Phải -->
                <div class="slider-group">
                    <h3>Chân Phải</h3>
                    <div class="control-row"><span class="label">Hông ngang (12)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(12, this.value)"><span class="val-disp" id="val12">90</span></div>
                    <div class="control-row"><span class="label">Đùi dọc (13)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(13, this.value)"><span class="val-disp" id="val13">90</span></div>
                    <div class="control-row"><span class="label">Đầu gối (14)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(14, this.value)"><span class="val-disp" id="val14">90</span></div>
                    <div class="control-row"><span class="label">Cổ chân dọc (15)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(15, this.value)"><span class="val-disp" id="val15">90</span></div>
                    <div class="control-row"><span class="label">Cổ chân ngang (16)</span><input type="range" min="0" max="180" value="90" oninput="updateServo(16, this.value)"><span class="val-disp" id="val16">90</span></div>
                </div>
            </div>
        </div>
        
        <!-- Visualization -->
        <div class="visual-box">
            <div id="robot-sim" class="robot">
                <div class="head"></div>
                <div class="body"></div>
                <div class="arm left"></div>
                <div class="arm right"></div>
                <div class="leg left"></div>
                <div class="leg right"></div>
            </div>
            <div class="status-display">
                <div class="label">Trạng thái</div>
                <div class="value" id="status-text">Kết nối</div>
            </div>
        </div>
    </div>

    <script>
        let currentMode = 'preset';
        let ws = null;
        let reconnectInterval = null;
        let reconnectDelay = 1000; // Start with 1 second
        const maxReconnectDelay = 10000; // Max 10 seconds
        
        // Khởi tạo WebSocket connection
        function initWebSocket() {
            const wsUrl = `ws://${window.location.hostname}/ws`;
            console.log('Connecting to WebSocket:', wsUrl);
            
            ws = new WebSocket(wsUrl);
            
            ws.onopen = function() {
                console.log('WebSocket connected');
                updateConnectionStatus(true);
                reconnectDelay = 1000; // Reset delay on successful connection
                if (reconnectInterval) {
                    clearInterval(reconnectInterval);
                    reconnectInterval = null;
                }
            };
            
            ws.onclose = function() {
                console.log('WebSocket disconnected');
                updateConnectionStatus(false);
                // Auto-reconnect with exponential backoff
                if (!reconnectInterval) {
                    reconnectInterval = setInterval(() => {
                        console.log('Attempting to reconnect...');
                        initWebSocket();
                        reconnectDelay = Math.min(reconnectDelay * 1.5, maxReconnectDelay);
                    }, reconnectDelay);
                }
            };
            
            ws.onerror = function(error) {
                console.error('WebSocket error:', error);
                updateConnectionStatus(false);
            };
            
            ws.onmessage = function(event) {
                try {
                    const data = JSON.parse(event.data);
                    console.log('Received:', data);
                    
                    // Xử lý response từ server nếu cần
                    if (data.status === 'error') {
                        console.error('Server error:', data.msg);
                    }
                } catch (e) {
                    console.error('Failed to parse message:', e);
                }
            };
        }
        
        function updateConnectionStatus(connected) {
            const statusText = document.getElementById('status-text');
            const statusDisplay = statusText.parentElement;
            
            if (connected) {
                statusText.innerText = 'Đã kết nối ✓';
                statusText.style.color = '#27ae60';
            } else {
                statusText.innerText = 'Mất kết nối ⚠';
                statusText.style.color = '#e74c3c';
            }
        }
        
        function sendMessage(message) {
            if (ws && ws.readyState === WebSocket.OPEN) {
                ws.send(JSON.stringify(message));
                return true;
            } else {
                console.error('WebSocket not connected');
                updateConnectionStatus(false);
                return false;
            }
        }
        
        function setMode(mode) {
            currentMode = mode;
            
            // Update button states
            document.querySelectorAll('.mode-btn').forEach(btn => {
                btn.classList.remove('active');
            });
            event.target.classList.add('active');
            
            // Toggle sliders
            const slidersContainer = document.getElementById('sliders-container');
            const lockNotice = document.getElementById('lock-notice');
            const poseSection = document.getElementById('pose-section');
            
            if (mode === 'custom') {
                slidersContainer.classList.remove('disabled');
                lockNotice.classList.remove('show');
                poseSection.style.opacity = '0.5';
            } else {
                slidersContainer.classList.add('disabled');
                lockNotice.classList.add('show');
                poseSection.style.opacity = '1';
            }
            
            const statusText = document.getElementById('status-text');
            if (ws && ws.readyState === WebSocket.OPEN) {
                statusText.innerText = mode === 'custom' ? 'Chế độ tùy chỉnh' : 'Chế độ tư thế mẫu';
            }
        }
        
        function updateServo(id, val) {
            if (currentMode !== 'custom') return;
            
            document.getElementById('val' + id).innerText = val;
            
            // Gửi qua WebSocket
            sendMessage({
                action: 'setAngle',
                id: id,
                value: parseInt(val)
            });
        }
        
        function sendPose(name) {
            let speed = document.getElementById('speed').value;
            
            // Gửi qua WebSocket
            sendMessage({
                action: 'move',
                pose: name,
                time: parseInt(speed)
            });
            
            // UI Feedback
            document.querySelectorAll('.pose-btn').forEach(b => b.classList.remove('active'));
            event.target.classList.add('active');
            
            // Visual Feedback
            const robot = document.getElementById('robot-sim');
            robot.className = 'robot ' + name;
            
            const poseNames = {
                'stand': 'Đứng nghiêm',
                'squat': 'Hạ thấp',
                'hello': 'Vẫy tay chào',
                'respect': 'Cúi chào',
                'relax': 'Nghỉ ngơi'
            };
            
            const statusText = document.getElementById('status-text');
            if (ws && ws.readyState === WebSocket.OPEN) {
                statusText.innerText = poseNames[name];
            }
        }
        
        // Initialize
        document.addEventListener('DOMContentLoaded', function() {
            document.querySelectorAll('input[type=range]').forEach(i => {
                i.value = 90;
            });
            document.getElementById('lock-notice').classList.add('show');
            
            // Khởi động WebSocket
            initWebSocket();
        });
    </script>
</body>
</html>
)=====";

#endif
