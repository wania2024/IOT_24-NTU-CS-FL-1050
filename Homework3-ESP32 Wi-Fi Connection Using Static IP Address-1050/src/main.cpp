/*
 * Embedded IoT Systems - Homework 3
 * ESP32 Wi-Fi Connection Using a Static IP Address
 *
 * Board     : ESP32 DevKit (simulated in Wokwi)
 * Framework : Arduino (PlatformIO)
 * Mode      : Wi-Fi Station (STA)
 *
 * The ESP32 does NOT ask a DHCP server for an address. Instead it uses
 * the IP address, gateway, subnet mask and DNS servers defined below.
 * WiFi.config() MUST be called before WiFi.begin().
 * 
 * Wania Abdul Basit 24-NTU-CS-FL-1050
 * 
 */

#include <Arduino.h>
#include <WiFi.h>

// ---------------------------------------------------------------------------
// 1. Wi-Fi credentials (Wokwi's virtual open access point needs no password)
// ---------------------------------------------------------------------------
const char *WIFI_SSID     = "Abdul Samad";
const char *WIFI_PASSWORD = "abmwas03231908";

// ---------------------------------------------------------------------------
// 2. Static network configuration
//    Wokwi's virtual network uses the 10.10.0.0/24 subnet (gateway 10.10.0.1).
//    The static address below is inside that subnet and is different from
//    the address (10.10.0.2) Wokwi would hand out by DHCP.
//    For a real home router, change these to match your router, e.g.
//    192.168.1.200 / 192.168.1.1 / 255.255.255.0
// ---------------------------------------------------------------------------
IPAddress staticIP(10, 10, 0, 50);       // Address we want the ESP32 to use
IPAddress gatewayIP(10, 10, 0, 1);       // Router / default gateway
IPAddress subnetMask(255, 255, 255, 0);  // Defines the local network (/24)
IPAddress primaryDNS(8, 8, 8, 8);        // Primary DNS (Google)
IPAddress secondaryDNS(8, 8, 4, 4);      // Secondary DNS (optional)

// Maximum time to wait for a connection before reporting a failure
const unsigned long WIFI_TIMEOUT_MS = 20000;

// Prints the connection status and the active network configuration
void printNetworkInfo() {
  Serial.println("WiFi Connected Successfully!");
  Serial.println("Network Configuration:");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());
  Serial.print("Subnet Mask: ");
  Serial.println(WiFi.subnetMask());
  Serial.print("Primary DNS: ");
  Serial.println(WiFi.dnsIP(0));
  Serial.print("Secondary DNS: ");
  Serial.println(WiFi.dnsIP(1));
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Step 1: Put the ESP32 in Station mode (it joins an existing network)
  WiFi.mode(WIFI_STA);

  // Step 2: Apply the static IP settings BEFORE WiFi.begin().
  //         Argument order: local IP, gateway, subnet, DNS1, DNS2
  if (!WiFi.config(staticIP, gatewayIP, subnetMask, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP configuration failed!");
  }

  // Step 3: Start the connection
  Serial.println("Connecting to WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // Step 4: Wait until WiFi.status() reports WL_CONNECTED (or time out)
  unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startTime < WIFI_TIMEOUT_MS) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  // Step 5: Report the result
  if (WiFi.status() == WL_CONNECTED) {
    printNetworkInfo();
  } else {
    Serial.println("WiFi connection failed (timeout). Check SSID/password.");
  }
}

void loop() {
  // Re-check the link every 10 s and reconnect if it was lost
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Reconnecting...");
    WiFi.reconnect();
  }
  delay(10000);
}
