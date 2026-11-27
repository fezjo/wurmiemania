// 00816098 FUN_00816098 size=39

undefined4 FUN_00816098(int *param_1,int param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  
  pcVar1 = *(code **)(param_2 + 4);
  if (*(byte *)(param_2 + 7) == 0xff) {
    return *(undefined4 *)((int)param_1 + ((uint)pcVar1 & 0xffffff));
  }
  if (*(byte *)(param_2 + 7) < 0xfe) {
    uVar2 = (*pcVar1)(param_1,*(undefined4 *)(param_2 + 0x10));
    return uVar2;
  }
  uVar2 = (**(code **)((int)(short)pcVar1 + *param_1))();
  return uVar2;
}

