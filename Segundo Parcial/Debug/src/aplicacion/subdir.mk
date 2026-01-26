################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../src/aplicacion/LEDS.cpp \
../src/aplicacion/aplicacion.cpp \
../src/aplicacion/inicializacion.cpp 

CPP_DEPS += \
./src/aplicacion/LEDS.d \
./src/aplicacion/aplicacion.d \
./src/aplicacion/inicializacion.d 

OBJS += \
./src/aplicacion/LEDS.o \
./src/aplicacion/aplicacion.o \
./src/aplicacion/inicializacion.o 


# Each subdirectory must supply rules for building sources it contributes
src/aplicacion/%.o: ../src/aplicacion/%.cpp src/aplicacion/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DDEBUG -D__CODE_RED -D__NEWLIB__ -DCORE_M0PLUS -D__MTB_BUFFER_SIZE=256 -D__USE_ROMDIVIDE -DCPP_USE_HEAP -D__LPC84X__ -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\firmware" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\src" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\src\aplicacion" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\1-io" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\2-gpio" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\3-PerifericoTemporizado" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\4-Timers" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\6-SalidasDigitales" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\7-EntradasDigitales" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\8-IntExt" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\9-Display" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\10-Teclado" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\11-Usart" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\12-lcd" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\13-adc" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\14-dac" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\9-Display\09A-barrido" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\9-Display\09B-segmentos" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\9-Display\09C-display" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\9-Display\09B-segmentos\segmentos-interfaz" -I"F:\DescargasLocales\workspacemcu\LEDS\LEDS\modulos\9-Display\09A-barrido\barrido-interfaz" -O0 -fno-common -g3 -gdwarf-4 -Wall -c -fmessage-length=0 -fno-builtin -ffunction-sections -fdata-sections -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0 -mthumb -fstack-usage -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-src-2f-aplicacion

clean-src-2f-aplicacion:
	-$(RM) ./src/aplicacion/LEDS.d ./src/aplicacion/LEDS.o ./src/aplicacion/aplicacion.d ./src/aplicacion/aplicacion.o ./src/aplicacion/inicializacion.d ./src/aplicacion/inicializacion.o

.PHONY: clean-src-2f-aplicacion

