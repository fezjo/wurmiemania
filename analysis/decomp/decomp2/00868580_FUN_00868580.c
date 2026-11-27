// 00868580 FUN_00868580 size=143

void FUN_00868580(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)0x868592;
  iVar1 = FUN_00803acc(param_2);
  puStack_18 = (undefined1 *)0x86859b;
  iVar2 = FUN_00803acc(param_1);
  if (iVar1 == iVar2) {
    puStack_18 = (undefined1 *)0x8685ad;
    piVar3 = FUN_0081c300((int *)PTR_PTR_008173c4,'\x01',(undefined4 *)0x0);
    puStack_1c = &LAB_00868600;
    uStack_20 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_20;
    puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00803d80(param_2,piVar3,0);
    FUN_0081b86c(piVar3,extraout_EDX,extraout_ECX,0,0);
    FUN_00803d80(param_1,piVar3,0);
    *in_FS_OFFSET = uStack_20;
    puStack_18 = (undefined1 *)0x868610;
    puStack_1c = (undefined1 *)0x8685ff;
    FUN_00803b84(piVar3);
    return;
  }
  puStack_18 = (undefined1 *)0x868610;
  FUN_0081995c(param_1,param_2);
  return;
}

