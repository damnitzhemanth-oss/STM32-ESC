/* THIS FIRMWARE IS JUST A DRAFT AND WAS MADE USING AI */

#include "stm32g4xx_hal.h"

#define INHA_PORT   GPIOA
#define INHA_PIN    GPIO_PIN_8
#define INHB_PORT   GPIOA
#define INHB_PIN    GPIO_PIN_9
#define INHC_PORT   GPIOA
#define INHC_PIN    GPIO_PIN_10
#define INLA_PORT   GPIOB
#define INLA_PIN    GPIO_PIN_13
#define INLB_PORT   GPIOB
#define INLB_PIN    GPIO_PIN_14
#define INLC_PORT   GPIOB
#define INLC_PIN    GPIO_PIN_15

#define SCLK_PORT   GPIOA
#define SCLK_PIN    GPIO_PIN_5
#define MOSI_PORT   GPIOA
#define MOSI_PIN    GPIO_PIN_7
#define MISO_PORT   GPIOA
#define MISO_PIN    GPIO_PIN_6
#define CS_PORT     GPIOA
#define CS_PIN      GPIO_PIN_4

#define FAULT_PORT  GPIOB
#define FAULT_PIN   GPIO_PIN_0
#define EN_PORT     GPIOB
#define EN_PIN      GPIO_PIN_1

#define HALL_A_PORT GPIOA
#define HALL_A_PIN  GPIO_PIN_15
#define HALL_B_PORT GPIOB
#define HALL_B_PIN  GPIO_PIN_12
#define HALL_C_PORT GPIOB
#define HALL_C_PIN  GPIO_PIN_9

#define THR_PORT    GPIOA
#define THR_PIN     GPIO_PIN_0
#define VBUS_PORT   GPIOB
#define VBUS_PIN    GPIO_PIN_10
#define NTC_PORT    GPIOB
#define NTC_PIN     GPIO_PIN_11

#define LED_PORT    GPIOB
#define LED_PIN     GPIO_PIN_5

SPI_HandleTypeDef  hspi1;
TIM_HandleTypeDef  htim1;
ADC_HandleTypeDef  hadc1;
UART_HandleTypeDef huart1;

volatile uint16_t adc_throttle = 0;
volatile uint16_t adc_vbus = 0;
volatile uint16_t adc_ntc = 0;

static void SystemClock_Config(void);
static void GPIO_Init(void);
static void SPI_Init(void);
static void TIM1_PWM_Init(void);
static void ADC_Init(void);
static void UART_Init(void);
static void DRV8323_Init(void);
static uint16_t drv_write(uint8_t addr, uint16_t data);
static void update_sensors(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    GPIO_Init();
    SPI_Init();
    TIM1_PWM_Init();
    ADC_Init();
    UART_Init();

    DRV8323_Init();

    HAL_GPIO_WritePin(EN_PORT, EN_PIN, GPIO_PIN_RESET);

    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);

    uint8_t fault_cnt = 0;

    while (1) {
        HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
        HAL_Delay(200);

        update_sensors();

        if (HAL_GPIO_ReadPin(FAULT_PORT, FAULT_PIN) == GPIO_PIN_RESET) {
            fault_cnt++;
            if (fault_cnt > 5) {
                HAL_GPIO_WritePin(EN_PORT, EN_PIN, GPIO_PIN_RESET);
                while (1) {
                    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
                    HAL_Delay(100);
                }
            }
        } else {
            fault_cnt = 0;
        }
    }
}

static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef osc = {0};
    RCC_ClkInitTypeDef clk = {0};

    osc.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    osc.HSEState       = RCC_HSE_ON;
    osc.PLL.PLLState   = RCC_PLL_ON;
    osc.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
    osc.PLL.PLLM       = RCC_PLLM_DIV2;
    osc.PLL.PLLN       = 85;
    osc.PLL.PLLR       = RCC_PLLR_DIV2;
    osc.PLL.PLLP       = RCC_PLLP_DIV2;
    osc.PLL.PLLQ       = RCC_PLLQ_DIV2;

    if (HAL_RCC_OscConfig(&osc) != HAL_OK) while (1);

    clk.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                       | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    clk.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_4) != HAL_OK) while (1);
}

static void GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};

    g.Pin   = LED_PIN;
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Pull  = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &g);

    g.Pin  = EN_PIN;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(EN_PORT, &g);

    g.Pin  = FAULT_PIN;
    g.Mode = GPIO_MODE_INPUT;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(FAULT_PORT, &g);

    g.Pin   = CS_PIN;
    g.Mode  = GPIO_MODE_OUTPUT_PP;
    g.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(CS_PORT, &g);
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET);

    g.Pin  = HALL_A_PIN;
    g.Mode = GPIO_MODE_ANALOG;
    g.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(HALL_A_PORT, &g);

    g.Pin  = HALL_B_PIN | HALL_C_PIN;
    HAL_GPIO_Init(HALL_B_PORT, &g);
}

static void SPI_Init(void)
{
    __HAL_RCC_SPI1_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};

    g.Pin       = SCLK_PIN | MOSI_PIN;
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_NOPULL;
    g.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(SCLK_PORT, &g);

    g.Pin       = MISO_PIN;
    g.Mode      = GPIO_MODE_AF_INPUT;
    HAL_GPIO_Init(MISO_PORT, &g);

    hspi1.Instance               = SPI1;
    hspi1.Init.Mode              = SPI_MODE_MASTER;
    hspi1.Init.Direction         = SPI_DIRECTION_2LINES;
    hspi1.Init.DataSize          = SPI_DATASIZE_16BIT;
    hspi1.Init.CLKPolarity       = SPI_POLARITY_LOW;
    hspi1.Init.CLKPhase          = SPI_PHASE_1EDGE;
    hspi1.Init.NSS               = SPI_NSS_SOFT;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
    hspi1.Init.FirstBit          = SPI_FIRSTBIT_MSB;
    hspi1.Init.TIMode            = SPI_TIMODE_DISABLE;
    hspi1.Init.CRCCalculation    = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCPolynomial     = 10;
    HAL_SPI_Init(&hspi1);
}

static void TIM1_PWM_Init(void)
{
    __HAL_RCC_TIM1_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_NOPULL;
    g.Speed     = GPIO_SPEED_FREQ_VERY_HIGH;
    g.Alternate = GPIO_AF6_TIM1;

    g.Pin = INHA_PIN | INHB_PIN | INHC_PIN;
    HAL_GPIO_Init(INHA_PORT, &g);

    g.Pin = INLA_PIN | INLB_PIN | INLC_PIN;
    HAL_GPIO_Init(INLA_PORT, &g);

    htim1.Instance               = TIM1;
    htim1.Init.Prescaler         = 0;
    htim1.Init.CounterMode       = TIM_COUNTERMODE_CENTERALIGNED1;
    htim1.Init.Period            = 4249;
    htim1.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_PWM_Init(&htim1);

    TIM_OC_InitTypeDef oc = {0};
    oc.OCMode       = TIM_OCMODE_PWM1;
    oc.Pulse        = 0;
    oc.OCPolarity   = TIM_OCPOLARITY_HIGH;
    oc.OCNPolarity  = TIM_OCNPOLARITY_HIGH;
    oc.OCFastMode   = TIM_OCFAST_DISABLE;
    oc.OCIdleState  = TIM_OCIDLESTATE_RESET;
    oc.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    HAL_TIM_PWM_ConfigChannel(&htim1, &oc, TIM_CHANNEL_1);
    HAL_TIM_PWM_ConfigChannel(&htim1, &oc, TIM_CHANNEL_2);
    HAL_TIM_PWM_ConfigChannel(&htim1, &oc, TIM_CHANNEL_3);

    TIM_BreakDeadTimeConfigTypeDef bdt = {0};
    bdt.OffStateRunMode  = TIM_OSSR_ENABLE;
    bdt.OffStateIDLEMode = TIM_OSSI_ENABLE;
    bdt.LockLevel        = TIM_LOCKLEVEL_OFF;
    bdt.DeadTime         = 34;
    bdt.BreakState       = TIM_BREAK_DISABLE;
    bdt.AutomaticOutput  = TIM_AUTOMATICOUTPUT_DISABLE;
    HAL_TIMEx_ConfigBreakDeadTime(&htim1, &bdt);
}

static void ADC_Init(void)
{
    __HAL_RCC_ADC12_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Mode = GPIO_MODE_ANALOG;
    g.Pull = GPIO_NOPULL;

    g.Pin = THR_PIN;
    HAL_GPIO_Init(THR_PORT, &g);

    g.Pin = VBUS_PIN | NTC_PIN;
    HAL_GPIO_Init(VBUS_PORT, &g);

    hadc1.Instance                   = ADC1;
    hadc1.Init.ClockPrescaler        = ADC_CLOCK_SYNC_PCLK_DIV4;
    hadc1.Init.Resolution            = ADC_RESOLUTION_12B;
    hadc1.Init.DataAlign             = ADC_DATAALIGN_RIGHT;
    hadc1.Init.ScanConvMode          = ADC_SCAN_ENABLE;
    hadc1.Init.EOCSelection          = ADC_EOC_SEQ_CONV;
    hadc1.Init.ContinuousConvMode    = DISABLE;
    hadc1.Init.NbrOfConversion       = 3;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv      = ADC_SOFTWARE_START;
    hadc1.Init.ExternalTrigConvEdge  = ADC_EXTERNALTRIGCONVEDGE_NONE;
    hadc1.Init.DMAContinuousRequests = DISABLE;
    hadc1.Init.Overrun               = ADC_OVR_DATA_OVERWRITTEN;
    hadc1.Init.OversamplingMode      = DISABLE;
    HAL_ADC_Init(&hadc1);

    ADC_ChannelConfTypeDef ch = {0};
    ch.SamplingTime = ADC_SAMPLETIME_47CYCLES_5;
    ch.SingleDiff   = ADC_SINGLE_ENDED;
    ch.OffsetNumber = ADC_OFFSET_NONE;
    ch.Offset       = 0;

    ch.Rank    = ADC_REGULAR_RANK_1;
    ch.Channel = ADC_CHANNEL_1;
    HAL_ADC_ConfigChannel(&hadc1, &ch);

    ch.Rank    = ADC_REGULAR_RANK_2;
    ch.Channel = ADC_CHANNEL_10;
    HAL_ADC_ConfigChannel(&hadc1, &ch);

    ch.Rank    = ADC_REGULAR_RANK_3;
    ch.Channel = ADC_CHANNEL_14;
    HAL_ADC_ConfigChannel(&hadc1, &ch);

    HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
}

static void update_sensors(void)
{
    HAL_ADC_Start(&hadc1);

    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        adc_throttle = HAL_ADC_GetValue(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        adc_vbus = HAL_ADC_GetValue(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
        adc_ntc = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_Stop(&hadc1);
}

static void UART_Init(void)
{
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin       = GPIO_PIN_7 | GPIO_PIN_8;
    g.Mode      = GPIO_MODE_AF_PP;
    g.Pull      = GPIO_NOPULL;
    g.Speed     = GPIO_SPEED_FREQ_LOW;
    g.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOB, &g);

    huart1.Instance          = USART1;
    huart1.Init.BaudRate     = 115200;
    huart1.Init.WordLength   = UART_WORDLENGTH_8B;
    huart1.Init.StopBits     = UART_STOPBITS_1;
    huart1.Init.Parity       = UART_PARITY_NONE;
    huart1.Init.Mode         = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    HAL_UART_Init(&huart1);
}

static uint16_t drv_write(uint8_t addr, uint16_t data)
{
    uint16_t frame = (1 << 15) | ((addr & 0x0F) << 11) | (data & 0x7FF);
    uint16_t resp = 0;

    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, (uint8_t*)&frame, (uint8_t*)&resp, 1, 100);
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET);

    return resp;
}

static void DRV8323_Init(void)
{
    drv_write(0x02, (3 << 5) | (1 << 4) | (1 << 0));
    drv_write(0x03, (12 << 4) | 12);
    drv_write(0x04, (1 << 8) | (12 << 4) | 12);
    drv_write(0x05, 0x14);
    drv_write(0x06, (3 << 4));
}

void HAL_MspInit(void)
{
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_RCC_PWR_CLK_ENABLE();
}