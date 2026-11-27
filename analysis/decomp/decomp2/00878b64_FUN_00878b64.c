// 00878b64 FUN_00878b64 size=111

void FUN_00878b64(int param_1,undefined4 *param_2,int *param_3)

{
  int iVar1;
  uint uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined4 *)0x0;
  puStack_20 = &LAB_00878bd3;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = param_2;
  FUN_00804988(param_3,param_2);
  uVar2 = 1;
  while( true ) {
    iVar1 = FUN_00878be4(param_1,(uint *)*param_3);
    if (iVar1 == 0) break;
    FUN_00808c08(uVar2,(int *)&local_c);
    FUN_00804c40(param_3,local_8,local_c);
    uVar2 = uVar2 + 1;
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00878bda;
  puStack_20 = (undefined1 *)0x878bd2;
  FUN_00804934((int *)&local_c);
  return;
}

