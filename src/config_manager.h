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

    // Szacunki przed zbudowaniem sprzetu (5x 10s2p, LED 3W, ~700mA @ pelnej mocy -
    // patrz docs/lighting-spectrum-recommendations.md) - do skalibrowania po
    // zmierzeniu realnego poboru na gotowym urzadzeniu.
    float idlePowerW = 5.0f;
    float p10[CHANNEL_COUNT] = {4, 4, 4, 4, 4};
    float p50[CHANNEL_COUNT] = {21, 21, 21, 21, 21};
    float p100[CHANNEL_COUNT] = {42, 42, 42, 42, 42};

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
