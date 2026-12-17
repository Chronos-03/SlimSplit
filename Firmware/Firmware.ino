#include <Arduino.h>
#include <bluefruit.h>

static constexpr uint8_t BT_PIN = A0;
static constexpr uint32_t R1_KOHM = 806;
static constexpr uint32_t R2_KOHM = 200;
static constexpr uint32_t ADC_REF_MV = 1200;
static constexpr uint32_t ADC_MAX = 4095;
static constexpr uint8_t ADC_SAMPLES = 16;

static constexpr uint8_t LOW_BATT_PCT = 20;
static constexpr uint32_t BATT_INTERVAL_MS = 30000;
static constexpr uint32_t DEBOUNCE_MS = 15;

static constexpr uint8_t COLS[5] = { D1, D2, D3, D4, D5 };
static constexpr uint8_t ROWS[5] = { D10, D9, D8, D7, D6 };

static constexpr uint8_t KEYMAP[5][5] = {
    { HID_KEY_KEYPAD_7, HID_KEY_KEYPAD_8,       HID_KEY_KEYPAD_9,     HID_KEY_KEYPAD_DIVIDE,   HID_KEY_BACKSPACE },
    { HID_KEY_KEYPAD_4, HID_KEY_KEYPAD_5,       HID_KEY_KEYPAD_6,     HID_KEY_KEYPAD_MULTIPLY, HID_KEY_TAB       },
    { HID_KEY_KEYPAD_1, HID_KEY_KEYPAD_2,       HID_KEY_KEYPAD_3,     HID_KEY_KEYPAD_SUBTRACT, HID_KEY_ESCAPE    },
    { HID_KEY_KEYPAD_0, HID_KEY_KEYPAD_DECIMAL, HID_KEY_KEYPAD_ENTER, HID_KEY_KEYPAD_ADD,      HID_KEY_SPACE     },
    { 0,                0,                      0,                    0,                       HID_KEY_RETURN    }
};

static constexpr uint16_t LIPO_MV[11] = {
    4200, 4100, 3980, 3880, 3810, 3760, 3720, 3680, 3620, 3500, 3300
};

BLEDis bledis;
BLEHidAdafruit blehid;
BLEBas blebas;

uint8_t rawMask[5] = {};
uint8_t stableMask[5] = {};
uint32_t colChangedAt[5] = {};
uint8_t lastPct = 255;
uint32_t lastBattMs = 0;

static uint16_t readBatteryMv() {
    uint32_t sum = 0;
    for (uint8_t i = 0; i < ADC_SAMPLES; ++i) {
        sum += analogRead(BT_PIN);
        delayMicroseconds(80);
    }
    uint64_t num = static_cast<uint64_t>(sum) * ADC_REF_MV * (R1_KOHM + R2_KOHM);
    uint64_t den = static_cast<uint64_t>(ADC_MAX) * ADC_SAMPLES * R2_KOHM;
    return static_cast<uint16_t>(num / den);
}

static uint8_t mvToPercent(uint16_t mv) {
    if (mv >= LIPO_MV[0]) return 100;
    if (mv <= LIPO_MV[10]) return 0;

    for (uint8_t i = 0; i < 10; ++i) {
        if (mv <= LIPO_MV[i] && mv >= LIPO_MV[i + 1]) {
            uint16_t span = LIPO_MV[i] - LIPO_MV[i + 1];
            uint8_t base = (9 - i) * 10;
            return base + static_cast<uint8_t>(((mv - LIPO_MV[i + 1]) * 10U + span / 2U) / span);
        }
    }
    return 0;
}

static void pushBattery(bool force) {
    uint8_t pct = mvToPercent(readBatteryMv());

#ifdef LED_RED
    digitalWrite(LED_RED, pct <= LOW_BATT_PCT ? LOW : HIGH);
#endif

    if (force || pct != lastPct) {
        lastPct = pct;
        blebas.write(pct);
        if (Bluefruit.connected()) {
            blebas.notify(pct);
        }
    }
}

static void onConnect(uint16_t) {
    pushBattery(true);
}

static void startAdv() {
    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addTxPower();
    Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
    Bluefruit.Advertising.addService(blehid);
    Bluefruit.Advertising.addService(blebas);
    Bluefruit.ScanResponse.addName();
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setInterval(32, 244);
    Bluefruit.Advertising.setFastTimeout(30);
    Bluefruit.Advertising.start(0);
}

static void scanMatrix() {
    uint32_t now = millis();
    bool dirty = false;

    for (uint8_t c = 0; c < 5; ++c) {
        digitalWrite(COLS[c], HIGH);
        delayMicroseconds(8);

        uint8_t mask = 0;
        for (uint8_t r = 0; r < 5; ++r) {
            if (KEYMAP[r][c] && digitalRead(ROWS[r]) == HIGH) {
                mask |= (1U << r);
            }
        }
        digitalWrite(COLS[c], LOW);

        if (mask != rawMask[c]) {
            rawMask[c] = mask;
            colChangedAt[c] = now;
        } else if (mask != stableMask[c] && (now - colChangedAt[c]) >= DEBOUNCE_MS) {
            stableMask[c] = mask;
            dirty = true;
        }
    }

    if (!dirty || !Bluefruit.connected()) return;

    uint8_t report[6] = {};
    uint8_t count = 0;
    for (uint8_t c = 0; c < 5 && count < 6; ++c) {
        uint8_t bits = stableMask[c];
        while (bits && count < 6) {
            uint8_t r = __builtin_ctz(bits);
            bits &= (bits - 1);
            report[count++] = KEYMAP[r][c];
        }
    }
    blehid.keyboardReport(0, report);
}

void setup() {
#ifdef LED_RED
    pinMode(LED_RED, OUTPUT);
    digitalWrite(LED_RED, HIGH);
#endif

    analogReference(AR_INTERNAL_1_2);
    analogReadResolution(12);
    pinMode(BT_PIN, INPUT);

    for (uint8_t pin : COLS) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }
    for (uint8_t pin : ROWS) {
        pinMode(pin, INPUT_PULLDOWN);
    }

    Bluefruit.begin();
    Bluefruit.setTxPower(4);
    Bluefruit.setName("XIAO 21-Key Pad");
    Bluefruit.Periph.setConnectCallback(onConnect);

    bledis.setManufacturer("Custom");
    bledis.setModel("XIAO-21K");
    bledis.begin();

    blebas.begin();
    pushBattery(true);

    blehid.begin();
    startAdv();
}

void loop() {
    scanMatrix();

    uint32_t now = millis();
    if (now - lastBattMs >= BATT_INTERVAL_MS) {
        lastBattMs = now;
        pushBattery(false);
    }

    delay(5);
}
