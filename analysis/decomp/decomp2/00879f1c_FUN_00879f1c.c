// 00879f1c FUN_00879f1c size=130

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00879f1c(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 *in_FS_OFFSET;
  bool bVar1;
  undefined4 uStack_14;
  undefined1 *puStack_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = (undefined1 *)((int)register0x00000010 + -4);
  puStack_10 = &LAB_00879f9e;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  bVar1 = _DAT_008c86f8 == 0;
  _DAT_008c86f8 = _DAT_008c86f8 + -1;
  if (bVar1) {
    local_8 = (undefined *)param_3;
    FUN_00870a90(0,param_2,param_3);
    FUN_00873f4c((int)PTR_PTR_0087252c,extraout_EDX,extraout_ECX);
    FUN_00873f4c((int)PTR_PTR_008726e8,extraout_EDX_00,extraout_ECX_00);
    FUN_00873f4c((int)PTR_PTR_008727d8,extraout_EDX_01,extraout_ECX_01);
    FUN_00873f4c((int)PTR_PTR_008728e4,extraout_EDX_02,extraout_ECX_02);
    FUN_00873f4c((int)PTR_PTR_00872a84,extraout_EDX_03,extraout_ECX_03);
    local_8 = PTR_PTR_00873b68;
    FUN_00818898(&local_8,0);
    FUN_00873d60(&DAT_00879fb0,PTR_PTR_00823e9c);
  }
  *in_FS_OFFSET = uStack_14;
  return;
}

