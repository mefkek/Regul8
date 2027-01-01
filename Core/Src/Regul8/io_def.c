#include <Regul8/io_def.h>

#include <math.h>

static uint32_t cntp = 0;

HAL_StatusTypeDef IO_Init(uint32_t PWM_ARR) {
    HAL_StatusTypeDef status;

    // Stop peripherals if already running
    HAL_TIM_PWM_Stop(IO_PWM_OUT, IO_PWM_OUT_PWM_CH);
    HAL_TIM_OC_Stop(IO_PWM_OUT, IO_PWM_OUT_CMP_CH);

    // Configure PWM period
    __HAL_TIM_SET_AUTORELOAD(IO_PWM_OUT, PWM_ARR);

    // 0% PWM baseline
    __HAL_TIM_SET_COMPARE(IO_PWM_OUT, IO_PWM_OUT_PWM_CH, 0U);

    // Baseline sampling point
    __HAL_TIM_SET_COMPARE(IO_PWM_OUT, IO_PWM_OUT_CMP_CH, PWM_ARR / 2U);

    // Encoder
    status = HAL_TIM_Encoder_Start(IO_ENCODER_IN, TIM_CHANNEL_ALL);
    if (status != HAL_OK) { return status; }

    // ADC (assume external trigger configured)
    status = HAL_ADC_Start(IO_CURRENT_ADC);
    if (status != HAL_OK) { return status; }

    // PWM
    status = HAL_TIM_PWM_Start(IO_PWM_OUT, IO_PWM_OUT_PWM_CH);
    if (status != HAL_OK) { return status; }

    // Start internal output compare
    status = HAL_TIM_OC_Start(IO_PWM_OUT, IO_PWM_OUT_CMP_CH);
    if (status != HAL_OK) { return status; }

    __HAL_TIM_SET_COUNTER(IO_ENCODER_IN, 0U);
    cntp = 0;

    return HAL_OK;
}

float GetSpeedIn(uint32_t cpr, uint8_t qdr, float dt) {
    const uint32_t cnt = __HAL_TIM_GET_COUNTER(IO_ENCODER_IN);
    cntp = cnt;

    const uint32_t dc = cnt - cntp;
    
    if (dt == 0.f || qdr == 0 || cpr == 0) { return 0.f; }

    float frac1 = (float)dc / (float)(cpr * qdr);   // dC / (CPR * QDR)
    float frac2 = (2 * M_PI) / dt;                  // 2pi/dt
    return frac1 * frac2;
}

float GetCurrentIn(float min, float max) {
    const uint16_t ADC_RESOLUTION = (1u << 12u) - 1u;
    const uint16_t raw = HAL_ADC_GetValue(IO_CURRENT_ADC);

    const float norm = (float)raw / (float)ADC_RESOLUTION;
    return min + norm * (max - min); 
}

void SetPWMOut(float out, float min, float max)
{
    out = fminf(fmaxf(out, min), max);          // clamp to user range
    out = fminf(fmaxf(out, -100.0f), 100.0f);   // clamp to hardware range

    HAL_GPIO_WritePin(
        IO_DIRECTION_OUT_PORT,
        IO_DIRECTION_OUT_PIN,
        (out >= 0.0f) ? GPIO_PIN_SET : GPIO_PIN_RESET
    );

    const float duty = fabsf(out) / 100.0f;

    const uint32_t arr = __HAL_TIM_GET_AUTORELOAD(IO_PWM_OUT);
    uint32_t pwm_compare = (uint32_t)(duty * (float)(arr + 1U));

    // Avoid exceeding ARR
    if (pwm_compare > arr) { pwm_compare = arr; }

    // Calculate middle of PWM OFF period for current sampling
    const uint32_t sample_compare = pwm_compare + (arr - pwm_compare) / 2U;

    __HAL_TIM_SET_COMPARE(IO_PWM_OUT, IO_PWM_OUT_PWM_CH, pwm_compare);
    __HAL_TIM_SET_COMPARE(IO_PWM_OUT, IO_PWM_OUT_CMP_CH, sample_compare);
}