// 008142c0 FUN_008142c0 size=91

void FUN_008142c0(VARIANTARG *param_1,VARIANTARG *param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  char *local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (char *)0x0;
  local_c = (char *)0x0;
  puStack_18 = &LAB_0081431b;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_00812e98(&local_8,param_1);
  FUN_00812e98((int *)&local_c,param_2);
  iVar1 = FUN_00808930(local_8,local_c);
  FUN_008141f4(iVar1,0);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00814322;
  puStack_18 = (undefined1 *)0x81431a;
  FUN_00804958((int *)&local_c,2);
  return;
}

