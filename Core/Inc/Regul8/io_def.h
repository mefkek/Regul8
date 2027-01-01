#pragma once

#include <main.h>

/** @brief Source of motor's encoder pulses */
#define IO_ENCODER_IN 1   
/** @brief Source of current measurment */
#define IO_CURRENT_ADC 1  
/** @brief Destination of regulator's pwm calculations */
#define IO_PWM_OUT 1      
/** @brief Destination of regulator's dir calcluations */
#define IO_DIRECTION_OUT 1

/**
 * @brief Calculate motor speed besed on encoder pulse counts
 * 
 * @param cpr Cycles per revelation (does not take timer config into account)
 * @param max Maximum motor speed [rad/s]
 * @return float Computed motor speed [rad/s]
 */
float GetSpeedIn(uint32_t cpr, float max);

/**
 * @brief Calculate motor current
 * 
 * @param min Current corresponding to AGND on \ref IO_CURRENT_ADC [A]
 * @param max Current corresponding to Vref on \ref IO_CURRENT_ADC [A]
 * @return float Computed current [A]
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