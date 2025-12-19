#include <test.h>


#define SOUND_PIN 1
#define SERVO_PIN 2

LiquidCrystal_I2C lcd(33, 16, 2);
Servo durianServo;

// ===== TinyML Globals =====
namespace
{
    tflite::ErrorReporter *error_reporter = nullptr;
    const tflite::Model *model = nullptr;
    tflite::MicroInterpreter *interpreter = nullptr;
    TfLiteTensor *input = nullptr;
    TfLiteTensor *output = nullptr;

    constexpr int kTensorArenaSize = 8 * 1024;
    uint8_t tensor_arena[kTensorArenaSize];
}
// ===== Setup =====
void setupTinyML()
{
    Serial.println("TinyML init...");

    static tflite::MicroErrorReporter micro_error_reporter;
    error_reporter = &micro_error_reporter;

    model = tflite::GetModel(dht_anomaly_model_tflite);
    if (model->version() != TFLITE_SCHEMA_VERSION)
    {
        Serial.println("Model schema mismatch!");
        return;
    }

    static tflite::AllOpsResolver resolver;

    static tflite::MicroInterpreter static_interpreter(
        model,
        resolver,
        tensor_arena,
        kTensorArenaSize,
        error_reporter);

    interpreter = &static_interpreter;

    if (interpreter->AllocateTensors() != kTfLiteOk)
    {
        Serial.println("AllocateTensors FAILED");
        return;
    }

    input = interpreter->input(0);
    output = interpreter->output(0);

    Serial.println("TinyML ready");
}

void test(void *pvParameters){

    Wire.begin(11, 12);
    Serial.begin(115200);

    pinMode(SOUND_PIN, INPUT);
    durianServo.attach(SERVO_PIN);
    durianServo.write(0);

    lcd.begin();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Durian AI");

    setupTinyML();

    while (1){

        int vote_chin = 0;
        int vote_chua = 0;
        float conf_sum = 0;

        for (int i = 0; i < 3; i++){

            durianServo.write(60);
            vTaskDelay(300 / portTICK_PERIOD_MS);
            durianServo.write(0);
            vTaskDelay(500 / portTICK_PERIOD_MS);

            int sound_raw = analogRead(SOUND_PIN);
            input->data.f[0] = (float)sound_raw / 4095.0f;

            if (interpreter->Invoke() != kTfLiteOk){
                Serial.println("Invoke failed");
                continue;
            }

            float score_chin = output->data.f[0];
            float score_chua = output->data.f[1];

            if (score_chin > score_chua){
                vote_chin++;
                conf_sum += score_chin;
            } else {
                vote_chua++;
                conf_sum += score_chua;
            }

            Serial.print("Lần ");
            Serial.print(i + 1);
            Serial.print(" | CHIN: ");
            Serial.print(score_chin, 3);
            Serial.print(" | CHUA: ");
            Serial.println(score_chua, 3);

            vTaskDelay(300 / portTICK_PERIOD_MS);
        }

        lcd.clear();
        lcd.setCursor(0, 0);

        if (vote_chin >= 2){
            lcd.print("Ket qua: CHIN");
        } else {
            lcd.print("Ket qua: CHUA");
        }

        lcd.setCursor(0, 1);
        lcd.print("Conf: ");
        lcd.print((conf_sum / 3.0) * 100, 1);
        lcd.print("%");

        Serial.print("Final vote CHIN: ");
        Serial.print(vote_chin);
        Serial.print(" | CHUA: ");
        Serial.println(vote_chua);

        vTaskDelay(5000 / portTICK_PERIOD_MS);
    }
}

