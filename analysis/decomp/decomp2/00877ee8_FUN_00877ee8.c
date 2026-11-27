// 00877ee8 FUN_00877ee8 size=38

uint FUN_00877ee8(int param_1)

{
  undefined1 uVar1;
  uint uVar2;
  undefined3 uVar3;
  
  if (*(int *)(param_1 + 0x38) != 0) {
    uVar2 = FUN_00877ee8(*(int *)(*(int *)(param_1 + 0x38) + 0x18));
    return uVar2;
  }
  uVar3 = (undefined3)((uint)param_1 >> 8);
  if ((*(char *)(param_1 + 0x20) == '\0') || ((byte)(*(char *)(param_1 + 0x20) - 3U) < 2)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
    uVar3 = 0;
  }
  return CONCAT31(uVar3,uVar1) ^ 1;
}

