// 0082d190 FUN_0082d190 size=118

void FUN_0082d190(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int *local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  if (param_2 != (int *)0x0) {
    *param_2 = 0;
  }
  puStack_18 = &LAB_0082d206;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (DAT_008c5934 == (int *)0x0) {
    DAT_008c5934 = FUN_0082d2a8((int *)PTR_DAT_0082d0fc,'\x01',0);
    puVar1 = puStack_14;
  }
  puStack_14 = puVar1;
  FUN_0082d31c(DAT_008c5934,param_1,(int *)&local_c);
  FUN_008062ec(local_8,local_c);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0082d20d;
  puStack_18 = (undefined1 *)0x82d205;
  FUN_008062d4((int *)&local_c);
  return;
}

