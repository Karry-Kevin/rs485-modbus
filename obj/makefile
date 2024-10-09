################################################################################
# MRS Version: 1.9.2
# 自动生成的文件。不要编辑！
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include ble/ble_profile/subdir.mk
-include ble/ble_ota/subdir.mk
-include ble/ble_mode/ble_multiCentPeri/subdir.mk
-include ble/ble_lib/subdir.mk
-include ble/ble_hal/subdir.mk
-include ble/subdir.mk
-include User/e3mu/subdir.mk
-include User/driver/subdir.mk
-include User/MultiButton/subdir.mk
-include User/subdir.mk
-include StdPeriphDriver/subdir.mk
-include Startup/subdir.mk
-include RVMSIS/subdir.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_UPPER_DEPS)),)
-include $(ASM_UPPER_DEPS)
endif
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

# Add inputs and outputs from these tool invocations to the build variables 
SECONDARY_FLASH += \
ble_template.hex \

SECONDARY_LIST += \
ble_template.lst \

SECONDARY_SIZE += \
ble_template.siz \


# 所有目标
all: ble_template.elf secondary-outputs

# 工具调用
ble_template.elf: $(OBJS) $(USER_OBJS)
	@	@	riscv-none-embed-gcc -march=rv32imac -mabi=ilp32 -mcmodel=medany -msmall-data-limit=8 -mno-save-restore -Os -fmessage-length=0 -fsigned-char -ffunction-sections -fdata-sections -fno-common -Wunused -Wuninitialized  -g -T "C:\MRS_DATA\workspace\ble_template\Ld\Link.ld" -nostartfiles -Xlinker --gc-sections -L"C:\MRS_DATA\workspace\ble_template\StdPeriphDriver" -L"C:\MRS_DATA\workspace\ble_template\ble\ble_lib" -Xlinker --print-memory-usage -Wl,-Map,"ble_template.map" --specs=nano.specs --specs=nosys.specs -o "ble_template.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@	@
ble_template.hex: ble_template.elf
	@	riscv-none-embed-objcopy -O ihex "ble_template.elf"  "ble_template.hex"
	@	@
ble_template.lst: ble_template.elf
	@	riscv-none-embed-objdump --source --all-headers --demangle --line-numbers --wide "ble_template.elf" > "ble_template.lst"
	@	@
ble_template.siz: ble_template.elf
	@	riscv-none-embed-size --format=berkeley "ble_template.elf"
	@	@
# 其他目标
clean:
	-$(RM) $(ASM_UPPER_DEPS)$(OBJS)$(SECONDARY_FLASH)$(SECONDARY_LIST)$(SECONDARY_SIZE)$(ASM_DEPS)$(S_DEPS)$(S_UPPER_DEPS)$(C_DEPS) ble_template.elf
	-@
secondary-outputs: $(SECONDARY_FLASH) $(SECONDARY_LIST) $(SECONDARY_SIZE)

.PHONY: all clean dependents

-include ../makefile.targets
