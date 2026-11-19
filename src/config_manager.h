#pragma once

#include <Arduino.h>

constexpr int CHANNEL_COUNT = 5;
constexpr int GROUP_COUNT = 6;
constexpr int MINUTES_PER_DAY = 24 * 60;

struct ChannelState
{
    float brightness = 0.0f;
    int autoOn = 360;
    int autoOff = 1080;
    int transitionMin = 30;
    uint32_t manualOverrideMs = 0;
};

struct GroupState
{
    String name;
    int mask = 0;
    int brightness = 0;
    int onMin = 360;
    int offMin = 1080;
    int transitionMin = 30;
};

struct EffectMoon
{
    int enabled = 0;
    int intensity = 8;
    int mask = 0;
    int active = 0;
    int nightStart = 1320;
    int nightEnd = 360;
    int transitionSec = 30;
    float phase = 0.0f;
    int lastSyncYm = 0;
    int riseMin = -1;
    int setMin = -1;
};

struct EffectRandom
{
    int enabled = 0;
    int intensity = 20;
    int days = 4;
    int durationMin = 10;
    int randomMode = 1;
    int mask = 0;
    int active = 0;
    int nextStartMin = -1;
    int endMin = -1;
    int currentStartMin = -1;
    int lastDayMarker = 0;
    int transitionSec = 3;
};

struct ManualEvent
{
    uint32_t counter = 0;
    uint32_t lastMs = 0;
    int channel = 0;
    float level = 0.0f;
    float transitionS = 0.0f;
    String source;
};

struct WiFiConfig
{
    bool configured = false;
    String ssid;
    String password;
    bool dhcp = true;
    String staticIp;
    String gateway;
    String subnet = "255.255.255.0";
};

struct MqttConfig
{
    bool enabled = false;
    String host;
    int port = 1883;
    String user;
    String password;
    String topic = "plant/lamp";
};

struct DeviceState
{
    ChannelState channels[CHANNEL_COUNT];
    GroupState groups[GROUP_COUNT];

    float outputLevels[CHANNEL_COUNT] = {0.0f};
    float globalBrightness = 1.0f;

    float fanTempThreshold = 40.0f;
    float emergencyTempThreshold = 75.0f;
    int fanCurrentLevel = 0;

    float energyDailyWh = 0.0f;
    float energyTotalWh = 0.0f;
    float energyPendingWh = 0.0f;

    // Zmierzone 2026-10-12 na gotowym urzadzeniu (zasilacz, wartosci LED pomniejszone
    // o 7W standby - idlePowerW ponizej). Model w estimatePowerW() (main.cpp) jest
    // liniowy 0-10-50-100%; posrednie pomiary (5/20/25/30/75%) daly odchylke <1W od
    // tej interpolacji, wiec 3 punkty wystarczaja bez zadnej zmiany ksztaltu modelu.
    float idlePowerW = 7.0f;
    float p10[CHANNEL_COUNT] = {8.0f, 8.0f, 8.0f, 8.0f, 8.0f};
    float p50[CHANNEL_COUNT] = {39.4f, 39.4f, 39.4f, 39.4f, 39.4f};
    float p100[CHANNEL_COUNT] = {76.6f, 76.6f, 76.6f, 76.6f, 76.6f};

    EffectMoon moon;
    EffectRandom storm;
    EffectRandom clouds;

    float coverFanLevel = 0.5f;
    int coverFanCycleEnabled = 0;
    int coverFanOnMin = 5;
    int coverFanOffMin = 5;
    int coverFanCyclePhase = 1;
    int coverFanCycleRemaining = -1;

    float temperatureC = 0.0f;
    float waterTemperatureC = 0.0f;
    // Adres ROM (hex, 16 znakow) czujnika DS18B20 przypisanego do radiatora lampy -
    // uczy sie go sam przy pierwszym boocie, gdy na magistrali OneWire jest dokladnie
    // jeden czujnik (patrz main.cpp). Drugi wykryty czujnik = woda w akwarium.
    String lampSensorAddrHex;
    uint16_t scheduleActiveMask = 0;

    ManualEvent lastManualEvent;
};

namespace ConfigManager
{
    int clampInt(int x, int lo, int hi);
    float clamp01(float x);
    bool begin();
    void setDefaults(DeviceState &state, WiFiConfig &wifi);
    bool load();
    bool save();
    void setWifiConfig(const WiFiConfig &cfg);
    WiFiConfig get_wifi_config();
    void saveNetworkConfig();
    bool factory_reset();
}
