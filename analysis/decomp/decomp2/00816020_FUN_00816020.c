// 00816020 FUN_00816020 size=64

void FUN_00816020(int *param_1,int param_2,undefined4 *param_3)

{
  code *pcVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  puVar3 = *(undefined4 **)(param_2 + 0x10);
  if (*(undefined4 **)(param_2 + 0x10) == (undefined4 *)0x80000000) {
    puVar3 = param_3;
  }
  pcVar1 = *(code **)(param_2 + 4);
  if (*(byte *)(param_2 + 7) == 0xff) {
    puVar3 = (undefined4 *)((int)param_1 + ((uint)pcVar1 & 0xffffff));
    uVar2 = puVar3[1];
    *param_3 = *puVar3;
    param_3[1] = uVar2;
    return;
  }
  if (*(byte *)(param_2 + 7) < 0xfe) {
    (*pcVar1)(param_1,puVar3);
    return;
  }
  (**(code **)((int)(short)pcVar1 + *param_1))();
  return;
}

