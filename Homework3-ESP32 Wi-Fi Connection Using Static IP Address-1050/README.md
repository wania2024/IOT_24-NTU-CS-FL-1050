# ESP32-Static-IP-Homework

**Course:** Embedded IoT Systems  
**Instructor:** Dr. Nasir Mahmood  
**Student Name:** Wania Abdul Basit  
**Registration No.:** 24-NTU-CS-FL-1050  

---

## 1. Objective
The goal of this assignment is to configure an ESP32 microcontroller in Station (`WIFI_STA`) mode to connect to a Wi-Fi access point using a **manually assigned Static IPv4 address** instead of obtaining one automatically via DHCP, and to verify the active network configuration through the Serial Monitor.

---

## 2. Hardware & Simulation Environment
* **Board:** ESP32 DevKitC v4 (simulated in Wokwi)
* **Development Tools:** Visual Studio Code, PlatformIO (`espressif32` platform, Arduino framework), and Wokwi Simulator extension
* **Hardware Connections:** No external sensors or peripherals required; output is monitored over UART Serial at `115200` baud.

---

## 3. Wi-Fi & Static IP Configuration

### Wi-Fi Credentials
| Parameter | Value |
| :--- | :--- |
| **SSID** | `Wokwi-GUEST` |
| **Password** | *(None — Open simulated network)* |

### Static Network Parameters
| Parameter | Configured Value | Purpose |
| :--- | :--- | :--- |
| **Static IP Address** | `10.10.0.55` | Fixed host IPv4 address assigned to the ESP32 |
| **Default Gateway** | `10.10.0.1` | Router IP used to forward traffic outside the local subnet |
| **Subnet Mask** | `255.255.255.0` | Defines the `10.10.0.0/24` local network boundary |
| **Primary DNS** | `8.8.8.8` | Primary server for resolving domain names to IP addresses |
| **Secondary DNS** | `8.8.4.4` | Optional fallback DNS server |

> **Deploying on Physical Hardware:** If testing on a physical ESP32 and home router, update `WIFI_SSID`, `WIFI_PASSWORD`, and the `IPAddress` declarations in `src/main.cpp` to match your router's subnet (e.g., `192.168.1.150` with gateway `192.168.1.1`).

---

## 4. Repository Structure
```text
ESP32-Static-IP-Homework/
├── src/
│   └── main.cpp          # ESP32 Static IP Wi-Fi connection firmware
├── platformio.ini        # PlatformIO build and serial monitor configuration
├── diagram.json          # Wokwi virtual ESP32 board definition
├── wokwi.toml            # Wokwi firmware binary/ELF path configuration
└── README.md             # Project documentation
```

---

## 5. How to Build and Run
1. Clone or download this repository and open the folder in **Visual Studio Code**.
2. Ensure both the **PlatformIO IDE** and **Wokwi Simulator** extensions are installed.
3. Build the firmware using PlatformIO (**PlatformIO: Build** or `pio run`) to generate `.pio/build/esp32dev/firmware.bin`.
4. Open the Command Palette (`Ctrl+Shift+P` or `F1`) and run **Wokwi: Start Simulator**.
5. View the **Serial Monitor** (`115200` baud) to inspect the connection status and assigned network parameters.

---

## 6. Expected Serial Monitor Output
```text
Initializing ESP32 Static IP Connection...
Static IP configuration applied successfully.
Connecting to SSID: Wokwi-GUEST
....
Wi-Fi connected!

--- ESP32 Network Configuration ---
Connection Status : WL_CONNECTED
IP Address        : 10.10.0.55
Gateway IP        : 10.10.0.1
Subnet Mask       : 255.255.255.0
Primary DNS       : 8.8.8.8
Secondary DNS     : 8.8.4.4
-----------------------------------
```

---

## 7. Simulation Note
Wokwi simulates Wi-Fi through a virtual NAT network (`10.10.0.0/24`) that normally assigns `10.10.0.2` via its built-in DHCP service. Depending on the Wokwi extension version, the virtual network bridge may either reflect the static configuration or override it with its virtual DHCP lease. This behavior is documented in the accompanying PDF report, and the same firmware is structured for direct deployment on a physical ESP32 and router.