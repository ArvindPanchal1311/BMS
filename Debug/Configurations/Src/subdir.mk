################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Configurations/Src/battery_config.c \
../Configurations/Src/battery_profiles.c \
../Configurations/Src/bq41z90_config.c 

OBJS += \
./Configurations/Src/battery_config.o \
./Configurations/Src/battery_profiles.o \
./Configurations/Src/bq41z90_config.o 

C_DEPS += \
./Configurations/Src/battery_config.d \
./Configurations/Src/battery_profiles.d \
./Configurations/Src/bq41z90_config.d 


# Each subdirectory must supply rules for building sources it contributes
Configurations/Src/%.o Configurations/Src/%.su Configurations/Src/%.cyclo: ../Configurations/Src/%.c Configurations/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -I../Drivers/SMBus/Inc -I../Drivers/UART/Inc -I../Middleware/BQ41Z90/Inc -I../Middleware/CLI/Inc -I../Middleware/LOGGING/Inc -I../Configurations/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Configurations-2f-Src

clean-Configurations-2f-Src:
	-$(RM) ./Configurations/Src/battery_config.cyclo ./Configurations/Src/battery_config.d ./Configurations/Src/battery_config.o ./Configurations/Src/battery_config.su ./Configurations/Src/battery_profiles.cyclo ./Configurations/Src/battery_profiles.d ./Configurations/Src/battery_profiles.o ./Configurations/Src/battery_profiles.su ./Configurations/Src/bq41z90_config.cyclo ./Configurations/Src/bq41z90_config.d ./Configurations/Src/bq41z90_config.o ./Configurations/Src/bq41z90_config.su

.PHONY: clean-Configurations-2f-Src

