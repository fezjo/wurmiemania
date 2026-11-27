// 0082bb10 FUN_0082bb10 size=92

void FUN_0082bb10(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = 0x82bb29;
  iVar1 = FUN_00803b54((int *)PTR_PTR_00823f84,'\x01',param_3);
  puStack_1c = &LAB_0082bb50;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  *(undefined4 *)(iVar1 + 8) = param_2;
  *(undefined4 *)(iVar1 + 0xc) = param_3;
  *in_FS_OFFSET = uStack_20;
  uStack_18 = 0x82bb6f;
  FUN_00829228(iVar1);
  uStack_18 = 0x82bb77;
  FUN_0082922c(*(int **)(param_1 + 0x28));
  *(int *)(param_1 + 0x28) = iVar1;
  return;
}

