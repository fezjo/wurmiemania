// 008787b4 FUN_008787b4 size=153

void FUN_008787b4(undefined4 *param_1,uint *param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  bool bVar3;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  bVar3 = true;
  puStack_1c = &LAB_0087884d;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_00804d40(param_2,(uint *)param_1[4]);
  if (!bVar3) {
    iVar1 = FUN_00803d80((int *)param_1[1],extraout_EDX,extraout_ECX);
    if ((*(byte *)(iVar1 + 0x1c) & 1) == 0) {
      puVar2 = (undefined4 *)FUN_00878be4(param_1[1],param_2);
      if (param_1 == puVar2) {
        FUN_00804988(param_1 + 4,param_2);
      }
      else {
        FUN_00878b64(param_1[1],param_2,&local_8);
        FUN_00804988(param_1 + 4,local_8);
      }
    }
    else {
      FUN_00804988(param_1 + 4,param_2);
    }
    iVar1 = FUN_00878788(*param_1,param_1[4]);
    param_1[5] = iVar1;
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00878854;
  puStack_1c = (undefined1 *)0x87884c;
  FUN_00804934(&local_8);
  return;
}

