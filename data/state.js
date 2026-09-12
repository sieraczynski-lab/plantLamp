// Stan aplikacji - pojedyncze źródło prawdy
window.appState = {
    // Stan kanałów
    channels: [
        { id: 1, name: 'Kanał1', wavelength: null, brightness: 70, timeOn: '10:00', timeOff: '20:00', transition: 30 },
        { id: 2, name: 'Kanał2', wavelength: null, brightness: 70, timeOn: '10:00', timeOff: '20:00', transition: 30 },
        { id: 3, name: 'Kanał3', wavelength: null, brightness: 70, timeOn: '10:00', timeOff: '20:00', transition: 30 },
        { id: 4, name: 'Kanał4', wavelength: null, brightness: 70, timeOn: '10:00', timeOff: '20:00', transition: 30 },
        { id: 5, name: 'Kanał5', wavelength: null, brightness: 70, timeOn: '10:00', timeOff: '20:00', transition: 30 }
    ],

    // Stan grup
    groups: [
        { id: 1, name: "Wszystkie", channels: [1, 2, 3, 4, 5], brightness: 100, timeOn: "10:00", timeOff: "20:00", transition: 30 }
    ],

    // Stan wentylatora (tryb ON/OFF)
    fan: {
        tempThreshold: 35,     // Próg temperatury w °C
        currentTemp: 26.5,     // Aktualna temperatura
        isOn: false,           // Stan włączenia (true/false)
        mode: 'on_off'         // Tryb sterowania
    },

    // Wentylator obudowy/pokrywy (GPIO4 PWM)
    coverFan: {
        speed: 50,             // Poziom PWM [0..100%]
        cycleEnabled: false,   // Tryb cykliczny
        cyclePhase: 1,         // 1=ON, 0=OFF
        cycleRemaining: -1,    // Minuty do zmiany fazy
        onMinutes: 5,          // Czas pracy [min]
        offMinutes: 5          // Czas przerwy [min]
    },

    energy: { power_w: 0, energy_wh_total: 0, energy_wh_daily: 0, energy_kwh_total: 0 },
    energyHistory: [], // tablica { t: timestamp_ms, dailyWh: number }

    // Obserwatorzy zmian stanu
    observers: [],

    // Metoda do aktualizacji stanu
    update(path, value) {
        const parts = path.split('.');
        let current = this;

        for (let i = 0; i < parts.length - 1; i++) {
            current = current[parts[i]];
        }

        current[parts[parts.length - 1]] = value;
        this.notifyObservers(path, value);
    },

    // Metody do zarządzania obserwatorami
    subscribe(callback) {
        this.observers.push(callback);
        return () => {
            this.observers = this.observers.filter(cb => cb !== callback);
        };
    },

    notifyObservers(path, value) {
        this.observers.forEach(callback => callback(path, value));
    },

    // Zarządzanie historią energii (prosta w pamięci przeglądarki, max 200 punktów)
    pushEnergySample(dailyWh) {
        const point = { t: Date.now(), dailyWh: Number(dailyWh) || 0 };
        this.energyHistory.push(point);
        if (this.energyHistory.length > 200) this.energyHistory.shift();
        this.notifyObservers('energy.history', [...this.energyHistory]);
    },
    getEnergySeries() {
        return [...this.energyHistory];
    },

    // Metody synchronizacji z ESPHome
    async syncChannel(channelId) {
        const channel = this.channels[channelId - 1];

        // Synchronizuj jasność
        await setChannelBrightness(channelId, channel.brightness);

        // Synchronizuj czasy
        const [onHours, onMinutes] = channel.timeOn.split(':').map(Number);
        const [offHours, offMinutes] = channel.timeOff.split(':').map(Number);

        await setChannelTimes(
            channelId,
            onHours,
            onMinutes,
            offHours,
            offMinutes,
            channel.transition
        );
    },

    async syncGroup(groupId) {
        const group = this.groups.find(g => g.id === groupId);
        if (!group) return;

        // Synchronizuj wszystkie kanały w grupie
        for (const channelId of group.channels) {
            await this.syncChannel(channelId);
        }
    },

    async syncFan() {
        // Wyślij aktualny próg temperatury do urządzenia
        await apiClient.setFanTempThreshold(this.fan.tempThreshold);
    },

    // Walidacja konfiguracji
    validateConfiguration() {
        const expectedChannelCount = 5; // Liczba kanałów (5 paneli LED)
        if (this.channels.length < expectedChannelCount) {
            const error = `Błąd konfiguracji: Znaleziono ${this.channels.length} kanałów, oczekiwano minimum ${expectedChannelCount}`;
            console.error(error);
            const validationError = document.getElementById('validation-error');
            if (validationError) {
                validationError.textContent = error;
                validationError.style.display = 'block';
            }
            return false;
        }

        const validationError = document.getElementById('validation-error');
        if (validationError) {
            validationError.style.display = 'none';
        }
        return true;
    },

    // Inicjalizacja stanu z ESPHome
    async initialize() {
        try {
            // Jeśli apiClient nie istnieje, użyj danych domyślnych
            if (typeof apiClient === 'undefined') {
                console.warn('API client nie jest dostępny, używam danych domyślnych');
                this.ready = true;
                return;
            }

            // Wykonaj walidację podczas inicjalizacji
            if (!this.validateConfiguration()) {
                console.warn('Inicjalizacja kontynuowana pomimo błędów walidacji');
            }

            // Pobierz stan kanałów i harmonogram równolegle
            const [states, schedule, fanData, fanConfig] = await Promise.all([
                apiClient.getStates(),
                apiClient.getSchedule(),
                apiClient.getFanState(),
                apiClient.getFanConfig()
            ]);

            // Aktualizuj jasność z /api/states
            states.forEach(state => {
                if (state.id.startsWith('channel_')) {
                    const channelId = parseInt(state.id.split('_')[1]);
                    const channel = this.channels[channelId - 1];
                    if (!channel) return;
                    // /api/states zwraca jasność w [0..1]
                    channel.brightness = Math.round(state.brightness * 100);
                }
            });

            // Aktualizuj harmonogram (timeOn/Off/transition) z /api/schedule
            // Serwer zwraca { channel: N, timeOn, timeOff, transition, brightness }
            if (Array.isArray(schedule)) {
                schedule.forEach(s => {
                    const channelId = Number(s.channel);
                    const channel = this.channels[channelId - 1];
                    if (!channel) return;
                    if (s.timeOn) channel.timeOn = s.timeOn;
                    if (s.timeOff) channel.timeOff = s.timeOff;
                    if (typeof s.transition === 'number') channel.transition = s.transition;
                });
            }

            this.fan.currentTemp = fanData?.temperature ?? 0;
            this.fan.isOn = fanData?.is_on ?? false;
            this.fan.tempThreshold = fanConfig?.temp_threshold ?? 35;
            this.fan.mode = fanConfig?.mode ?? 'on_off';

            // Pobierz energię
            const energy = await apiClient.getEnergyStatus();
            if (energy) {
                this.energy = energy;
                this.pushEnergySample(energy.energy_wh_daily);
            }

            // Powiadom obserwatorów o inicjalizacji
            this.notifyObservers('initialized', true);
        } catch (error) {
            console.error('Błąd inicjalizacji stanu:', error);
        }
    }
};

// Eksportuj stan aplikacji
window.appState = appState;
