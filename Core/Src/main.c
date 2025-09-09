/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>

/* Kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2; // Assurez-vous que votre UART est bien huart2

/* Global handle pour la queue */
QueueHandle_t Global_Queue_Handle = 0;

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);

/* Prototypes des tâches */
void sender_task(void *p);
void receiver_task(void *p);

/*
 * Permet à printf() de fonctionner correctement avec la sortie de débogage (SWV ou UART).
 * C'est une implémentation commune pour rediriger les entrées/sorties standard.
 */
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
  return ch;
}


/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* Initialisation HAL, horloge, etc. */
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init(); // Initialise l'UART pour la sortie printf

  printf("System Initialized. Starting FreeRTOS...\r\n");

  /* Création de la Queue */
  // Crée une queue pouvant contenir 3 éléments de la taille d'un entier (int).
  Global_Queue_Handle = xQueueCreate(3, sizeof(int));

  /* Création des Tâches */
  if (Global_Queue_Handle != NULL)
  {
    // Création de la tâche d'envoi (sender)
    xTaskCreate(
        sender_task,          // Pointe vers la fonction de la tâche
        "Sender Task",        // Nom de la tâche (pour le débogage)
        128,                  // Taille de la pile (stack size) en mots
        NULL,                 // Paramètre passé à la tâche
        1,                    // Priorité de la tâche
        NULL                  // Handle de la tâche (optionnel)
    );

    // Création de la tâche de réception (receiver)
    xTaskCreate(
        receiver_task,
        "Receiver Task",
        128,
        NULL,
        1,
        NULL
    );

    printf("Tasks and Queue created successfully.\r\n");
    /* Démarrage du planificateur (scheduler) FreeRTOS */
    vTaskStartScheduler();
  }
  else
  {
    printf("Failed to create the queue.\r\n");
  }


  /* Le code n'atteindra jamais ce point sauf en cas de problème avec le scheduler */
  while (1)
  {
  }
}

/**
  * @brief Tâche qui envoie un entier incrémental à la queue toutes les 2 secondes.
  */
void sender_task(void *p)
{
  // Supprime l'avertissement du compilateur pour le paramètre non utilisé
  (void)p;

  int i = 0;
  while(1)
  {
    printf("Send %i to receiver task\r\n", i);

    // Envoie la valeur de 'i' à la queue.
    // Attend jusqu'à 1000 ticks (1 seconde) si la queue est pleine.
    if (!xQueueSend(Global_Queue_Handle, &i, pdMS_TO_TICKS(1000)))
    {
      printf("Failed to send to queue\r\n");
    }

    // Incrémente la valeur à envoyer
    ++i;

    // Met la tâche en pause pendant 2000 ticks (2 secondes par défaut)
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

/**
  * @brief Tâche qui attend de recevoir un entier de la queue et l'affiche.
  */
void receiver_task(void *p)
{
  (void)p;

  int rx_int = 0;
  while(1)
  {
    // Attend de recevoir une donnée, sans limite de temps (portMAX_DELAY).
    // La tâche sera dans l'état "Bloqué" et ne consommera AUCUN CPU pendant l'attente.
    if(xQueueReceive(Global_Queue_Handle, &rx_int, portMAX_DELAY))
    {
      printf("Received %i\r\n", rx_int);
    }
    // Avec portMAX_DELAY, le 'else' n'est théoriquement jamais atteint
    // sauf si la queue est supprimée pendant que la tâche attend.
  }
}


// --- Fonctions d'initialisation générées par CubeIDE ---
// Laissez ces fonctions telles qu'elles sont générées par l'outil.
// Je les inclus ici pour que le code soit complet.

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_USART2_UART_Init(void)
{
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  // ... autres initialisations GPIO si nécessaire
}

void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
}
