// 0081f634 FUN_0081f634 size=119

void FUN_0081f634(int param_1,undefined4 param_2,undefined4 param_3,undefined *param_4,
                 undefined4 param_5)

{
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  uint local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)0x81f649;
  local_8 = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',param_3);
  puStack_18 = &LAB_0081f6ab;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  (*(code *)param_4)(param_5,local_8);
  FUN_00821840(param_1,10,extraout_ECX);
  local_c = (**(code **)*local_8)();
  FUN_0081f5e8(param_1,&local_c,4);
  FUN_0081f5e8(param_1,(undefined4 *)local_8[1],local_c);
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0081f6b2;
  puStack_18 = (undefined1 *)0x81f6aa;
  FUN_00803b84(local_8);
  return;
}

