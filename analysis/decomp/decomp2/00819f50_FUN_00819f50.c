// 00819f50 FUN_00819f50 size=142

void FUN_00819f50(int *param_1,int *param_2)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x819f69;
  uVar2 = FUN_00803d10(param_2,(int)PTR_PTR_00816d60);
  if ((char)uVar2 == '\0') {
    puStack_18 = (undefined1 *)0x819fdf;
    FUN_0081995c(param_1,param_2);
    return;
  }
  puStack_18 = (undefined1 *)0x819f75;
  (**(code **)(*param_1 + 0x20))();
  puStack_1c = &LAB_00819fce;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00819ffc(param_1);
  iVar3 = FUN_0081a0a0((int)param_2);
  if (-1 < iVar3 + -1) {
    iVar5 = 0;
    do {
      uVar2 = FUN_0081a0a8((int)param_2,iVar5);
      piVar4 = (int *)FUN_00819f30(param_1,extraout_EDX,extraout_ECX);
      (**(code **)(*piVar4 + 8))(piVar4,uVar2);
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  puVar1 = puStack_18;
  *in_FS_OFFSET = uStack_20;
  puStack_18 = (undefined1 *)0x819fdf;
  puStack_1c = (undefined1 *)0x819fcd;
  (**(code **)(*param_1 + 0x24))(param_1,*param_1,puVar1);
  return;
}

