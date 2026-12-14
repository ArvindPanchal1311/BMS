################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Middleware/BQ41Z90/Src/bq41z90_safety.c \
../Middleware/BQ41Z90/Src/svc_bq41z90.c 

OBJS += \
./Middleware/BQ41Z90/Src/bq41z90_safety.o \
./Middleware/BQ41Z90/Src/svc_bq41z90.o 

C_DEPS += \
./Middleware/BQ41Z90/Src/bq41z90_safety.d \
./Middleware/BQ41Z90/Src/svc_bq41z90.d 


# Each subdirectory must supply rules for building sources it contributes
Middleware/BQ41Z90/Src/%.o Middleware/BQ41Z90/Src/%.su Middleware/BQ41Z90/Src/%.cyclo: ../Middleware/BQ41Z90/Src/%.c Middleware/BQ41Z90/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -I../Drivers/SMBus/Inc -I../Drivers/UART/Inc -I../Middleware/BQ41Z90/Inc -I../Middleware/CLI/Inc -I../Middleware/LOGGING/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Middleware-2f-BQ41Z90-2f-Src

clean-Middleware-2f-BQ41Z90-2f-Src:
	-$(RM) ./Middleware/BQ41Z90/Src/bq41z90_safety.cyclo ./Middleware/BQ41Z90/Src/bq41z90_safety.d ./Middleware/BQ41Z90/Src/bq41z90_safety.o ./Middleware/BQ41Z90/Src/bq41z90_safety.su ./Middleware/BQ41Z90/Src/svc_bq41z90.cyclo ./Middleware/BQ41Z90/Src/svc_bq41z90.d ./Middleware/BQ41Z90/Src/svc_bq41z90.o ./Middleware/BQ41Z90/Src/svc_bq41z90.su

.PHONY: clean-Middleware-2f-BQ41Z90-2f-Src

