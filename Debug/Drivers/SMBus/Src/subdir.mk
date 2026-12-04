################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Drivers/SMBus/Src/drv_smbus.c 

OBJS += \
./Drivers/SMBus/Src/drv_smbus.o 

C_DEPS += \
./Drivers/SMBus/Src/drv_smbus.d 


# Each subdirectory must supply rules for building sources it contributes
Drivers/SMBus/Src/%.o Drivers/SMBus/Src/%.su Drivers/SMBus/Src/%.cyclo: ../Drivers/SMBus/Src/%.c Drivers/SMBus/Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m4 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F302x8 -c -I../Core/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc -I../Drivers/STM32F3xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F3xx/Include -I../Drivers/CMSIS/Include -I../Application/Inc -I../Drivers/SMBus/Inc -I../Drivers/UART/Inc -I../Middleware/BQ41Z90/Inc -I../Middleware/CLI/Inc -I../Middleware/LOGGING/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv4-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Drivers-2f-SMBus-2f-Src

clean-Drivers-2f-SMBus-2f-Src:
	-$(RM) ./Drivers/SMBus/Src/drv_smbus.cyclo ./Drivers/SMBus/Src/drv_smbus.d ./Drivers/SMBus/Src/drv_smbus.o ./Drivers/SMBus/Src/drv_smbus.su

.PHONY: clean-Drivers-2f-SMBus-2f-Src

