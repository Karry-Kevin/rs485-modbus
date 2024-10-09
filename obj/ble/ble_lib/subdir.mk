################################################################################
# MRS Version: 1.9.2
# 自动生成的文件。不要编辑！
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
S_UPPER_SRCS += \
../ble/ble_lib/ble_task_scheduler.S 

OBJS += \
./ble/ble_lib/ble_task_scheduler.o 

S_UPPER_DEPS += \
./ble/ble_lib/ble_task_scheduler.d 


# Each subdirectory must supply rules for building sources it contributes
ble/ble_lib/%.o: ../ble/ble_lib/%.S
	@	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -c -o "$@" "$<"
	@	@

