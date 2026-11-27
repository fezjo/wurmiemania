// 0081f738 FUN_0081f738 size=146

void FUN_0081f738(int param_1,int param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 uVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  uVar1 = *(undefined4 *)(param_1 + 0x20);
  *(undefined4 *)(param_1 + 0x20) = 0;
  puStack_20 = &LAB_0081f7ca;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  FUN_00821840(param_1,0xe,param_3);
  uVar4 = extraout_ECX;
  uVar5 = extraout_EDX;
  if (param_2 != 0) {
    iVar2 = FUN_0081a0a0(param_2);
    uVar4 = extraout_ECX_00;
    uVar5 = extraout_EDX_00;
    if (-1 < iVar2 + -1) {
      iVar6 = 0;
      do {
        FUN_0081ffc4(param_1,uVar5,uVar4);
        piVar3 = (int *)FUN_0081a0a8(param_2,iVar6);
        FUN_00820018(param_1,piVar3);
        FUN_0081ffcc(param_1,extraout_EDX_01,extraout_ECX_01);
        iVar6 = iVar6 + 1;
        iVar2 = iVar2 + -1;
        uVar4 = extraout_ECX_02;
        uVar5 = extraout_EDX_02;
      } while (iVar2 != 0);
    }
  }
  FUN_0081ffcc(param_1,uVar5,uVar4);
  *in_FS_OFFSET = uStack_24;
  *(undefined4 *)(param_1 + 0x20) = uVar1;
  return;
}

