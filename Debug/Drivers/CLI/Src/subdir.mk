################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/CLI/Src/cli.c 

OBJS += \
./Drivers/CLI/Src/cli.o 

C_DEPS += \
./Drivers/CLI/Src/cli.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/CLI/Src/%.o Drivers/CLI/Src/%.su Drivers/CLI/Src/%.cyclo: ../Drivers/CLI/Src/%.c Drivers/CLI/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -I../Drivers/BQ41Z90/Inc -I../Drivers/CLI/Inc -I../Drivers/SMBus/Inc -I../Drivers/UART/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-CLI-2f-Src

clean-Drivers-2f-CLI-2f-Src:
	-$(RM) ./Drivers/CLI/Src/cli.cyclo ./Drivers/CLI/Src/cli.d ./Drivers/CLI/Src/cli.o ./Drivers/CLI/Src/cli.su

.PHONY: clean-Drivers-2f-CLI-2f-Src

