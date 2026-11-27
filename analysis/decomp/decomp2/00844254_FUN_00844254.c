// 00844254 FUN_00844254 size=175

void FUN_00844254(int param_1,int param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  undefined4 extraout_ECX;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  puStack_1c = &LAB_00844303;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_8 = param_2;
  (**(code **)(**(int **)(param_4 + -4) + 0x10))(*(int **)(param_4 + -4),&local_8,4);
  (**(code **)(**(int **)(param_4 + -4) + 0x10))(*(int **)(param_4 + -4),param_1 + 0x10,1);
  (**(code **)(**(int **)(param_4 + -4) + 0x10))(*(int **)(param_4 + -4),param_1 + 0x20,4);
  iVar2 = param_4;
  FUN_00842860(param_1,&local_c);
  FUN_008441dc(local_c,extraout_EDX,extraout_ECX,iVar2);
  if (*(int *)(param_1 + 8) != 0) {
    iVar1 = param_4;
    FUN_00844254(*(int *)(param_1 + 8),local_8 + 1,iVar2,param_4);
    iVar2 = iVar1;
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    FUN_00844254(*(int *)(param_1 + 0xc),local_8,iVar2,param_4);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0084430a;
  puStack_1c = (undefined1 *)0x844302;
  FUN_00804934(&local_c);
  return;
}

