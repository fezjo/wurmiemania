// 0082b9a4 FUN_0082b9a4 size=154

void FUN_0082b9a4(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  HICON pHVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_e;
  undefined4 local_8;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if (*(int *)(iVar1 + 0xc) == 0) {
    if (*(int *)(iVar1 + 8) == 0) {
      puStack_20 = (undefined1 *)0x82b9c7;
      FUN_00825fcc();
      param_3 = extraout_ECX;
    }
    puStack_20 = (undefined1 *)0x82b9d3;
    local_8 = (int *)FUN_00803b54((int *)PTR_PTR_00817348,'\x01',param_3);
    puStack_24 = &LAB_0082ba31;
    uStack_28 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_28;
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    iVar2 = FUN_0082b8f0(param_1,extraout_EDX,extraout_ECX_00);
    if (iVar2 == DAT_008c58a4) {
      FUN_0080315c(&local_e,6,0);
      FUN_0081bab0(local_8,&local_e,6);
    }
    else {
      pHVar3 = (HICON)FUN_0082b8f0(param_1,extraout_EDX_00,extraout_ECX_01);
      FUN_00827064(local_8,pHVar3,'\0');
    }
    *in_FS_OFFSET = uStack_28;
    *(int **)(iVar1 + 0xc) = local_8;
  }
  return;
}

