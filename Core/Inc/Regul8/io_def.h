#pragma once

#include <main.h>
#include <adc.h>
#include <tim.h>

/** @brief Source of motor's encoder pulses */
#define IO_ENCODER_IN (&htim3)
/** @brief Source of current measurment */
#define IO_CURRENT_ADC (&hadc1)
/** @brief Destination of regulator's pwm calculations */
#define IO_PWM_OUT (&htim4) 
#define IO_PWM_OUT_PWM_CH (TIM_CHANNEL_1)
#define IO_PWM_OUT_CMP_CH (TIM_CHANNEL_4)
/** @brief Destination of regulator's dir calcluations (pin) */
#define IO_DIRECTION_OUT_PIN (DIR_OUT_Pin)
/** @brief Destination of regulator's dir calcluations (port) */
#define IO_DIRECTION_OUT_PORT (DIR_OUT_GPIO_Port)

/**
 * @brief Initialize hardware IO
 * @details Reinitializes the hardware setup
 *
 * @param PWM_ARR PWM timer ARR register
 * @return HAL_StatusTypeDef 
 */
HAL_StatusTypeDef IO_Init(uint32_t PWM_ARR);

/**
 * @brief Calculate motor speed besed on encoder pulse counts
 * 
 * @details It is calculated as:
 * \f$ \omega = \frac{\Delta C \cdot 2\pi}{cpr \cdot qdr \cdot dt} \f$ 
 *
 * @param cpr Cycles per revelation
 * @param qdr Quadrature decoding multiplier
 * @param dt Sampling time [s]
 * @return float Computed motor speed [rad/s]
 */
float GetSpeedIn(uint32_t cpr, uint8_t qdr, float dt);

/**
 * @brief Calculate motor current
 * 
 * @param min Current corresponding to AGND on \ref IO_CURRENT_ADC [A]
 * @param max Current corresponding to Vref on \ref IO_CURRENT_ADC [A]
 * @return float Computed current [A]
 *
 * @note Assumes that adc assigned to current measuring is triggered by
 * @note IO_PWM_OUT CC event at channel defined by IO_PWM_OUT_CMP_CH.
 * @note This is done to measure the current in the middle of PWM off peroid
 */
float GetCurrentIn(float min, float max);

/**
 * @brief Write PWM output to \ref IO_PWM_OUT and direction
 * to \ref IO_DIRECTION_OUT
 * 
 * @param out Output value [%]
 * @param min Minimum clamp [%]
 * @param max Maximum clamp [%]
 *
 * @note All ranges are clamped to (-100, 100)% regardless of min and max values
 */
void SetPWMOut(float out, float min, float max);