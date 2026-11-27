// 0082178c FUN_0082178c size=166

void FUN_0082178c(int param_1,LPCWSTR param_2)

{
  int iVar1;
  uint uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  uint *local_10;
  uint *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (uint *)0x0;
  local_10 = (uint *)0x0;
  puStack_24 = &LAB_00821832;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  FUN_008065f8((int *)param_2,(int *)&local_c);
  iVar1 = FUN_00804bf4((int)local_c);
  uVar2 = FUN_008051ac((int)param_2);
  if (iVar1 < (int)(uVar2 * 2)) {
    FUN_00804bbc((int *)&local_10,param_2);
    FUN_008216a0(param_1,local_10,local_c);
  }
  else {
    FUN_00821840(param_1,0x12,extraout_ECX);
    local_8 = FUN_008051ac((int)param_2);
    FUN_0081f5e8(param_1,&local_8,4);
    FUN_0081f5e8(param_1,(undefined4 *)param_2,local_8 * 2);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00821839;
  puStack_24 = (undefined1 *)0x821829;
  FUN_00804934((int *)&local_10);
  puStack_24 = (undefined1 *)0x821831;
  FUN_00804934((int *)&local_c);
  return;
}

