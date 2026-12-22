# Smart Box – 01 basic

> **Drahtlose LED-Steuerung über eigenes WLAN** – ganz ohne App, ohne Router und ohne Internetverbindung.

Die **Smart Box** basiert auf einem ESP8266-Mikrocontroller, der ein eigenes lokales WLAN-Netzwerk bereitstellt und eine moderne Weboberfläche zur Steuerung von drei Ausgängen hostet.

---

## 📱 Kurzanleitung zur Bedienung

Für die Nutzung sind **keine technischen Vorkenntnisse** und **keine App-Installation** erforderlich.

### 1. Mit dem WLAN der Smart Box verbinden
1. Öffne auf deinem Smartphone, Tablet oder Laptop die **WLAN-Einstellungen**.
2. Wähle das Netzwerk **`STAAG-smtBx`** aus.
3. Gib das Passwort **`steepangle`** ein und stelle die Verbindung her.

### 2. Steuerseite öffnen
* **Schnellstart per QR-Code:** Scanne mit der Kamera deines Smartphones den **QR-Code auf der Rückseite** der Smart Box und tippe auf den angezeigten Link (`http://192.168.4.1`).
* **Manuell im Browser:** Öffne einen beliebigen Webbrowser (z. B. Safari, Chrome, Firefox) und gib oben in die Adresszeile **`192.168.4.1`** ein.

### 3. Lichter steuern
* **⚡ LED 0 / LED 1 / LED 2:** Tippe auf eine Schaltfläche, um den jeweiligen Ausgang **ein- oder auszuschalten**. Ein leuchtender Punkt auf der rechten Seite signalisiert den aktiven Zustand.
* **✨ Rainbow Blink:** Startet eine kurze Lauflicht-Sequenz über alle drei Kanäle. Anschließend kehren alle Ausgänge automatisch in ihren vorherigen Zustand zurück.

> [!NOTE]
> **Kein Internet verfügbar?**
> Dein Gerät zeigt möglicherweise den Hinweis *„Kein Internet“* an. Das ist völlig normal – die Smart Box baut ihr eigenes lokales Netzwerk ausschließlich für die direkte Steuerung auf.

---

## 🛠️ Technische Übersicht

Für Entwickler und interessierte Anwender sind hier die wichtigsten Eckdaten der Firmware zusammengefasst:

| Eigenschaft | Konfiguration / Wert |
| :--- | :--- |
| **Mikrocontroller** | ESP8266 (`ESP8266WiFi`, `ESP8266WebServer`) |
| **WLAN-Modus** | Soft-AP (Access Point) |
| **SSID** | `STAAG-smtBx` |
| **Passwort** | `steepangle` |
| **IP-Adresse / Gateway** | `192.168.4.1` (Subnetz `255.255.255.0`, Port `80`) |
| **Hardware-Pins** | `LED 0` (red) $\rightarrow$ `D1` (GPIO 5)<br>`LED 1` (green) $\rightarrow$ `D2` (GPIO 4)<br>`LED 2` (blue) $\rightarrow$ `D3` (GPIO 0) |

### API-Endpunkte
* `GET /` – Liefert das responsive HTML/CSS/JS-Control-Panel aus dem Flash-Speicher (`PROGMEM`) aus.
* `GET /led0`, `/led1`, `/led2` – Schaltet den jeweiligen Ausgang um (*Toggle*) und gibt den aktuellen Status als JSON zurück (z. B. `{"led0":1}`).
* `GET /blink` – Führt das Hin- und Her-Lauflicht aus, stellt den ursprünglichen Zustand wieder her und antwortet mit `{"status":"ok"}`.

---

Kommunikations- & Digitaltechnik - PraM  
HTBLuVA Salzburg / PBE