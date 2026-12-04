// CrowPanel 2.1" rotary board — implements the board HAL (core/board.h) by delegating to
// this board's drivers (display, touch, encoder, PCF8574 expander). backlightSet /
// encoderDelta / knobEvent / knobPressed / knobDown are defined in those drivers; this
// file only provides boardInit(), the one-call bring-up.
#include "core/board.h"
#include "pins.h"
#include "display.h"
#include "touch.h"
#include "encoder.h"
#include "pcf8574.h"
#include "config_server.h"   // the nest's :8080 web config (room/brightness/name)
#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>

bool boardInit() {
  bool ok = true;
  // The board owns the shared I2C bus (the PCF8574 + touch controller sit on it).
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  Wire.setClock(400000);
  // The PCF8574 hosts LCD/touch power+reset and the knob button, so it must init before
  // the display/touch that depend on it.
  if (!pcf8574Init()) { Serial.println("[board] PCF8574 not responding — check I2C wiring"); ok = false; }
  if (!displayInit()) { Serial.println("[board] display init FAILED"); ok = false; }  // ST7701 RGB + LVGL
  touchInit();     // registers the CST816 as an LVGL pointer indev (needs LVGL up)
  encoderInit();   // EC11 quadrature via PCNT
  configServerStart();   // web config on :8080; its task waits for WiFi (appBoot connects later)
  return ok;
}

// --- Ring, tap, info screen: peripherals of the sonos-button family, none of them on this board.
// See core/board.h for what each one means.
void ringSet(uint8_t /*pct*/) {}                 // no illuminated button ring
int  batteryPercent() { return -1; }   // mains-powered
int  batteryMilliVolts() { return -1; }
bool tapDetected() { return false; }             // no IMU
bool infoScreenPresent() { return false; }       // this board has a REAL screen; the info screen
                                                 // HAL is the button-v3 signpost panel, not this
void infoScreenShow(const char *, const char *, const char *const *, uint8_t) {}
void infoScreenOff() {}

// No onboard audio codec/speaker on this board — local playback is a no-op here.
bool localAudioPlay(const char * /*path*/) { return false; }
void localAudioStop() {}
bool localAudioActive() { return false; }
void localAudioSetVolume(uint8_t /*pct*/) {}
const char *localFileUrl(const char * /*path*/) { return nullptr; }
const char *localManagerUrl() { return nullptr; }   // no local storage, so nothing to manage
// The nest now serves a web config page on :8080 (config_server.cpp) — this is what the portal's
// "Open config" points at. Valid only once WiFi is up; nullptr before then.
const char *boardConfigUrl() {
  if (WiFi.status() != WL_CONNECTED) return nullptr;
  static String url;
  url = "http://" + WiFi.localIP().toString() + ":8080";
  return url.c_str();
}
void localTracksRefresh() {}
int  localTrackCount() { return 0; }
const char *localTrackName(int) { return nullptr; }
const char *localTrackPath(int) { return nullptr; }

// No microphone on this board — wake-word detection is a no-op here.
bool wakeWordInit() { return false; }
void wakeWordSetEnabled(bool) {}
int  wakeWordPoll() { return -1; }
const char *wakeWordPhrase(int) { return nullptr; }
int  wakeWordCount() { return 0; }

// No speaker on this board (or none wired for UI feedback) — see core/board.h.
void uiSoundPlay(UiSound) {}

// no storage of any kind on this board.
const char *localStorageRoot() { return nullptr; }

// On-die radio: a dead link is a Wi-Fi problem, not a transport one, so the normal reconnect
// path is the right and only recovery. See core/board.h.
bool netLinkRecover(const char *) { return false; }
