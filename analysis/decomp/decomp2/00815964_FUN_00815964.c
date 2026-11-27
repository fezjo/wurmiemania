// 00815964 FUN_00815964 size=61

void FUN_00815964(int *param_1,int param_2,undefined4 *param_3)

{
  code *pcVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)(param_2 + 0x10);
  if (*(undefined4 **)(param_2 + 0x10) == (undefined4 *)0x80000000) {
    puVar2 = param_3;
  }
  pcVar1 = *(code **)(param_2 + 8);
  if (*(byte *)(param_2 + 0xb) == 0xff) {
    FUN_00815910((int *)((int)param_1 + ((uint)pcVar1 & 0xffffff)),param_3);
    return;
  }
  if (*(byte *)(param_2 + 0xb) < 0xfe) {
    (*pcVar1)(param_1,puVar2);
    return;
  }
  (**(code **)((int)(short)pcVar1 + *param_1))();
  return;
}

