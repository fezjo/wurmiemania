// 008252c4 FUN_008252c4 size=21

void FUN_008252c4(int param_1,undefined4 *param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10);
  *param_2 = *(undefined4 *)(iVar1 + 0x10);
  param_2[1] = *(undefined4 *)(iVar1 + 0x14);
  param_2[2] = *(undefined4 *)(iVar1 + 0x18);
  param_2[3] = *(undefined4 *)(iVar1 + 0x1c);
  *param_2 = 0;
  return;
}

