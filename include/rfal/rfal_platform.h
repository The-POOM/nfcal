/******************************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2020 STMicroelectronics</center></h2>
  *
  * Licensed under ST MYLIBERTY SOFTWARE LICENSE AGREEMENT (the "License");
  * You may not use this file except in compliance with the License.
  * You may obtain a copy of the License at:
  *
  *        http://www.st.com/myliberty
  *
  * Unless required by applicable law or agreed to in writing, software 
  * distributed under the License is distributed on an "AS IS" BASIS, 
  * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied,
  * AND SPECIFICALLY DISCLAIMING THE IMPLIED WARRANTIES OF MERCHANTABILITY,
  * FITNESS FOR A PARTICULAR PURPOSE, AND NON-INFRINGEMENT.
  * See the License for the specific language governing permissions and
  * limitations under the License.
  *
******************************************************************************/

/*! \file
 *
 *  \author Gustavo Patricio
 *
 *  \brief Platform specific definition layer
 *  
 *  This should contain all platform and hardware specifics such as 
 *  GPIO assignment, system resources, locks, IRQs, etc
 *  
 *  Each distinct platform/system/board must provide this definitions 
 *  for all SW layers to use
 *
 *  Modified for Linux platform.
 *  
 */

#ifndef RFAL_PLATFORM_H
#define RFAL_PLATFORM_H

/*
******************************************************************************
* INCLUDES
******************************************************************************
*/
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include "pltf_timer.h"
#ifdef RFAL_USE_I2C
#include "i2c.h"
#else
//#include "pltf_spi.h"
#endif
#include "pltf_gpio.h"
#include "st25r3916_irq.h"
#include "bsp_pong.h"
/*
******************************************************************************
* GLOBAL DEFINES
******************************************************************************
*/

#if !defined(__WEAK) && defined(__GNUC__)
#define __WEAK        __attribute__((weak))
#endif

#define ST25R391X_COM_SINGLETXRX                                   /*!< Enable single SPI frame transmission */

#define ST25R_SS_PIN                                      /*!< GPIO pin used for ST25R SPI SS                    */
#define ST25R_SS_PORT                                     /*!< GPIO port used for ST25R SPI SS port              */

/* Set the GPIO pin number used as interrupt line to receive interrupts from ST25R */
#define ST25R_INT_PIN               PIN_NUM_INT_NFC //7                     /*!< GPIO pin used for ST25R External Interrupt         */
#define ST25R_INT_PORT              8//(fd_GPIOs[0])         /*!< GPIO port used for ST25R External Interrupt        */

#ifdef LED_FIELD_Pin
#define PLATFORM_LED_FIELD_PIN      LED_FIELD_Pin         /*!< GPIO pin used as field LED                        */
#endif

#ifdef LED_FIELD_GPIO_Port
#define PLATFORM_LED_FIELD_PORT     LED_FIELD_GPIO_Port   /*!< GPIO port used as field LED                       */
#endif


/*
******************************************************************************
* GLOBAL MACROS
******************************************************************************
*/

#define platformProtectST25RComm()                i2c_lock()                                      /*!< Protect unique access to ST25R communication channel - IRQ disable on single thread environment (MCU) ; Mutex lock on a multi thread environment */
#define platformUnprotectST25RComm()              i2c_unlock()                                    /*!< Unprotect unique access to ST25R communication channel - IRQ enable on a single thread environment (MCU) ; Mutex unlock on a multi thread environment */
//
#define platformProtectWorker()                   pltf_protect_worker()                                   /*!< Protect RFAL Worker/Task/Process from concurrent execution on multi thread platforms   */
#define platformUnprotectWorker()                 pltf_unprotect_worker()                                 /*!< Unprotect RFAL Worker/Task/Process from concurrent execution on multi thread platforms */
//
#define platformProtectST25RIrqStatus()           pltf_protect_interrupt_status()                         /*!< Acquire the lock for safe access of RFAL interrupt status variable */
#define platformUnprotectST25RIrqStatus()         pltf_unprotect_interrupt_status()                       /*!< Release the lock aquired for safe accessing of RFAL interrupt status variable */
#define platformIrqST25R3916PinInitialize()         do { pltf_gpio_init(); pltf_gpio_interrupt_init(); } while(0)

#define platformIsr()                                 st25r3916Isr()

#define platformGpioSet(port, pin)                    pltf_gpio_set(port, pin)       /*!< Turns the given GPIO High */
#define platformGpioClear(port, pin)                  pltf_gpio_clear(port, pin)     /*!< Turns the given GPIO Low  */
#define platformGpioToggle(port, pin)                 (platformGpioIsHigh(port, pin) ? platformGpioClear( port, pin) : platformGpioSet(port, pin))  /*!< Toggles the given GPIO    */
#define platformGpioIsHigh(port, pin)                 (pltf_gpio_read_pin(port, pin) == GPIO_PIN_SET)               /*!< Checks if the given GPIO is High */
#define platformGpioIsLow(port, pin)                  (!platformGpioIsHigh(port, pin))                        /*!< Checks if the given GPIO is Low  */

#define platformLedsInitialize()                                                                               /*!< Initializes the pins used as LEDs to outputs*/
#define platformLedOff(port, pin)                     platformGpioClear(port, pin)                             /*!< Turns the given LED Off */ /* Support for old board version MB1325-A */
#define platformLedOn(port, pin)                      platformGpioSet(port, pin)                               /*!< Turns the given LED On  */ /* Support for old board version MB1325-A */

#define platformTimerCreate(t)                        pltf_timer_create(t)                                        /*!< Create a timer with the given time (ms)     */
#define platformTimerIsExpired(t)                     pltf_timer_is_expired(t)                                     /*!< Checks if the given timer is expired        */
#define platformTimerDestroy(t)                       pltf_timer_destroy(t)                                       /*!< Destroy a timer                             */

#define platformDelay(t)                              usleep((t)*1000U)                                        /*!< Performs a delay for the given time (ms)    */

#define platformGetSysTick()                          pltf_timer_get_sys_tick_ms()                                  /*!< Get System Tick (1 tick = 1 ms)             */

#define platformSpiTxRx(txBuf, rxBuf, len)            spiTxRx(txBuf, rxBuf, len)                               /*!< SPI transceive                              */


#define platformI2CTx(txBuf, len, last, txOnly)       i2c_tx_dev(ST25R3916_I2C_ADDR,txBuf, len, last, txOnly)                         /*!< I2C Transmit                                */
#define platformI2CRx(rxBuf, len)                     i2c_rx_dev(ST25R3916_I2C_ADDR,rxBuf, len)                                       /*!< I2C Receive                                 */
#define platformI2CStart()                            i2c_start()                                              /*!< I2C Start condition                         */
#define platformI2CStop()                                                                                      /*!< I2C Stop condition                          */
#define platformI2CRepeatStart()                                                                               /*!< I2C Repeat Start                            */
#define platformI2CSlaveAddrWR(add)                                                                            /*!< I2C Slave address for Write operation       */
#define platformI2CSlaveAddrRD(add)                                                                            /*!< I2C Slave address for Read operation        */

#define platformLog(...)                              do { printf(__VA_ARGS__); fflush(stdout); } while(0);    /*!< Log  method                                 */

/*
******************************************************************************
* RFAL FEATURES CONFIGURATION
******************************************************************************
*/

#define RFAL_FEATURE_LISTEN_MODE               true       /*!< Enable/Disable RFAL support for Listen Mode                               */
#define RFAL_FEATURE_WAKEUP_MODE               true       /*!< Enable/Disable RFAL support for the Wake-Up mode                          */
#define RFAL_FEATURE_LOWPOWER_MODE             false      /*!< Enable/Disable RFAL support for the Low Power mode                        */
#define RFAL_FEATURE_NFCA                      true       /*!< Enable/Disable RFAL support for NFC-A (ISO14443A)                         */
#define RFAL_FEATURE_NFCB                      true       /*!< Enable/Disable RFAL support for NFC-B (ISO14443B)                         */
#define RFAL_FEATURE_NFCF                      true       /*!< Enable/Disable RFAL support for NFC-F (FeliCa)                            */
#define RFAL_FEATURE_NFCV                      true       /*!< Enable/Disable RFAL support for NFC-V (ISO15693)                          */
#define RFAL_FEATURE_T1T                       false       /*!< Enable/Disable RFAL support for T1T (Topaz)                               */
#define RFAL_FEATURE_T2T                       false       /*!< Enable/Disable RFAL support for T2T                                       */
#define RFAL_FEATURE_T4T                       true       /*!< Enable/Disable RFAL support for T4T                                       */
#define RFAL_FEATURE_ST25TB                    false       /*!< Enable/Disable RFAL support for ST25TB                                    */
#define RFAL_FEATURE_ST25xV                    false       /*!< Enable/Disable RFAL support for ST25TV/ST25DV                             */
#define RFAL_FEATURE_DYNAMIC_ANALOG_CONFIG     false      /*!< Enable/Disable Analog Configs to be dynamically updated (RAM)             */
#define RFAL_FEATURE_DPO                       false      /*!< Enable/Disable RFAL Dynamic Power Output support                          */
#define RFAL_FEATURE_ISO_DEP                   true       /*!< Enable/Disable RFAL support for ISO-DEP (ISO14443-4)                      */
#define RFAL_FEATURE_ISO_DEP_POLL              true       /*!< Enable/Disable RFAL support for Poller mode (PCD) ISO-DEP (ISO14443-4)    */
#define RFAL_FEATURE_ISO_DEP_LISTEN            true       /*!< Enable/Disable RFAL support for Listen mode (PICC) ISO-DEP (ISO14443-4)   */
#define RFAL_FEATURE_NFC_DEP                   false       /*!< Enable/Disable RFAL support for NFC-DEP (NFCIP1/P2P)                      */

#define RFAL_FEATURE_ISO_DEP_IBLOCK_MAX_LEN    256U       /*!< ISO-DEP I-Block max length. Please use values as defined by rfalIsoDepFSx */
#define RFAL_FEATURE_NFC_DEP_BLOCK_MAX_LEN     254U       /*!< NFC-DEP Block/Payload length. Allowed values: 64, 128, 192, 254           */
#define RFAL_FEATURE_NFC_RF_BUF_LEN            258U       /*!< RF buffer length used by RFAL NFC layer                                   */

#define RFAL_FEATURE_ISO_DEP_APDU_MAX_LEN      512U       /*!< ISO-DEP APDU max length                                                   */
#define RFAL_FEATURE_NFC_DEP_PDU_MAX_LEN       512U       /*!< NFC-DEP PDU max length                                                    */

/*
 ******************************************************************************
 * RFAL OPTIONAL MACROS            (Do not modify)
 ******************************************************************************
 */

#ifndef platformProtectST25RIrqStatus
    #define platformProtectST25RIrqStatus()            /*!< Protect unique access to IRQ status var - IRQ disable on single thread environment (MCU) ; Mutex lock on a multi thread environment */
#endif /* platformProtectST25RIrqStatus */

#ifndef platformUnprotectST25RIrqStatus
    #define platformUnprotectST25RIrqStatus()          /*!< Unprotect the IRQ status var - IRQ enable on a single thread environment (MCU) ; Mutex unlock on a multi thread environment         */
#endif /* platformUnprotectST25RIrqStatus */

#ifndef platformProtectWorker
    #define platformProtectWorker()                    /* Protect RFAL Worker/Task/Process from concurrent execution on multi thread platforms   */
#endif /* platformProtectWorker */

#ifndef platformUnprotectWorker
    #define platformUnprotectWorker()                  /* Unprotect RFAL Worker/Task/Process from concurrent execution on multi thread platforms */
#endif /* platformUnprotectWorker */

#ifndef platformIrqST25RPinInitialize
    #define platformIrqST25RPinInitialize()            /*!< Initializes ST25R IRQ pin                     */
#endif /* platformIrqST25RPinInitialize */                                                                
                                                                                                          
#ifndef platformIrqST25RSetCallback                                                                       
    #define platformIrqST25RSetCallback( cb )          /*!< Sets ST25R ISR callback                       */
#endif /* platformIrqST25RSetCallback */                                                                  
                                                                                                          
#ifndef platformLedsInitialize                                                                            
    #define platformLedsInitialize()                   /*!< Initializes the pins used as LEDs to outputs  */
#endif /* platformLedsInitialize */                                                                       
                                                                                                          
#ifndef platformLedOff                                                                                    
    #define platformLedOff( port, pin )                /*!< Turns the given LED Off                       */
#endif /* platformLedOff */                                                                               
                                                                                                          
#ifndef platformLedOn                                                                                     
    #define platformLedOn( port, pin )                 /*!< Turns the given LED On                        */
#endif /* platformLedOn */                                                                                
                                                                                                          
#ifndef platformLedToggle                                                                                 
    #define platformLedToggle( port, pin )             /*!< Toggles the given LED                         */
#endif /* platformLedToggle */                                                                            
                                                                                                          
#ifndef platformGetSysTick                                                                                
    #define platformGetSysTick()                       /*!< Get System Tick ( 1 tick = 1 ms)              */
#endif /* platformGetSysTick */                                                                           
                                                                                                          
#ifndef platformTimerDestroy                                                                              
    #define platformTimerDestroy( timer )              /*!< Stops and released the given timer            */
#endif /* platformTimerDestroy */                                                                         
                                                                                                          
#ifndef platformLog                                                                                       
    #define platformLog(...)                           /*!< Log method                                    */
#endif /* platformLog */

#ifndef platformAssert                                                                             
    #define platformAssert( exp )                      /*!< Asserts whether the given expression is true */
#endif /* platformAssert */

#ifndef platformErrorHandle                                                                             
    #define platformErrorHandle()                      /*!< Global error handler or trap                 */
#endif /* platformErrorHandle */


#endif /* RFAL_PLATFORM_H */
