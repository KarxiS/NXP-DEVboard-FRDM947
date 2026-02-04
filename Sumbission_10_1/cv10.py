import serial
import time
import json
import urllib.parse

# --- KONFIGURACIA ---
UCO = "582937"
PORT = "COM3"  # Zmente podla potreby
BAUD = 115200
WIFI_SSID = "PV198"
WIFI_PASS = "lDo53b8xp6aR"
BASE_URL = "http://www.fi.muni.cz/~xrohlin/"

# Otvorenie serioveho portu
try:
    ser = serial.Serial(PORT, BAUD, timeout=2)
    print(f"Port {PORT} otvoreny.")
except Exception as e:
    print(f"Chyba portu: {e}")
    exit()

def send_at(cmd, wait_for="OK", timeout=10):
    """Posle AT prikaz a caka na odpoved."""
    print(f"PC -> ESP: {cmd}")
    ser.write(f"{cmd}\r\n".encode())
    
    start = time.time()
    lines = []
    while time.time() - start < timeout:
        if ser.in_waiting:
            line = ser.readline().decode(errors='ignore').strip()
            if line:
                print(f"ESP -> PC: {line}")
                lines.append(line)
                if wait_for in line:
                    return lines
                if "ERROR" in line:
                    return lines
    return lines

def get_json_from_esp(params):
    """Posle HTTP GET cez ESP a vrati JSON."""
    # Zlozenie URL
    query = urllib.parse.urlencode(params)
    url = f"{BASE_URL}?{query}"
    
    # Prikaz pre HTTP GET
    lines = send_at(f'AT+HTTPCGET="{url}"', wait_for="OK", timeout=10)
    
    # Hladanie JSONu v odpovedi
    # Format: +HTTPCGET:<len>,{...}
    for line in lines:
        if line.startswith("+HTTPCGET:"):
            try:
                # Odrezeme vsetko pred prvou ciarkou
                json_str = line.split(",", 1)[1]
                return json.loads(json_str)
            except:
                pass
    return None

# --- HLAVNY PROGRAM ---

# 1. Inicializacia a Wi-Fi
send_at("AT")
send_at("AT+CWMODE=1")
print("Pripajam na Wi-Fi...")
send_at(f'AT+CWJAP="{WIFI_SSID}","{WIFI_PASS}"', wait_for="WIFI GOT IP", timeout=20)

# 2. Start behu
print("Startujem beh...")
resp = get_json_from_esp({'uco': UCO})

if resp and resp.get('status') == 'ok':
    run_id = resp['run_id']
    print(f"Beh zacaty! ID: {run_id}")
    
    # 3. Slučka pohybu
    while True:
        print("Idem na sever...")
        move_resp = get_json_from_esp({
            'uco': UCO,
            'run': run_id,
            'move': 'north'
        })
        
        if not move_resp:
            print("Chyba komunikacie, skusam znova...")
            continue
            
        status = move_resp.get('status')
        print(f"Stav: {status}, Miestnost: {move_resp.get('room')}")
        
        if status == 'success':
            print("HOTOVO! Flag:", move_resp.get('reward'))
            break
        elif status in ['locked', 'blocked']:
            print("Narazil som, koncim.")
            break
            
        time.sleep(0.5)
else:
    print("Nepodarilo sa zacat beh.")

ser.close()
