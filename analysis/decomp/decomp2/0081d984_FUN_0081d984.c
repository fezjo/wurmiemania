// 0081d984 FUN_0081d984 size=105

void FUN_0081d984(int *param_1,int *param_2,uint param_3)

{
  int iVar1;
  uint extraout_ECX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  
  if (param_1[0xc] == 0) {
    puStack_10 = (undefined1 *)0x81d9a3;
    iVar1 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',param_3);
    param_1[0xc] = iVar1;
    puStack_14 = &LAB_0081d9df;
    uStack_18 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_18;
    puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_0081d9f4(param_1,param_2,extraout_ECX);
    FUN_0081cf44(param_1);
    *in_FS_OFFSET = uStack_18;
    puStack_10 = (undefined1 *)0x81d9f0;
    puStack_14 = (undefined1 *)0x81d9de;
    FUN_0081d088((int)param_1);
    return;
  }
  puStack_10 = (undefined1 *)0x81d9f0;
  FUN_0081d9f4(param_1,param_2,param_3);
  return;
}

