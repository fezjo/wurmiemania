// 0085cff8 FUN_0085cff8 size=128

void FUN_0085cff8(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar4;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar5;
  undefined4 extraout_EDX_01;
  int iVar6;
  undefined1 *puVar7;
  undefined1 local_8 [4];
  
  puVar7 = local_8 + 4;
  iVar1 = FUN_0085cd38(param_1);
  if (-1 < iVar1 + -1) {
    iVar6 = 0;
    do {
      iVar2 = FUN_0085cd40(param_1,iVar6);
      FUN_0085cff8(iVar2);
      iVar6 = iVar6 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  uVar3 = FUN_0085c874(param_1);
  uVar4 = extraout_ECX;
  uVar5 = extraout_EDX;
  if ((char)uVar3 == '\0') {
    FUN_0085cb64(param_1);
    uVar3 = FUN_0085c874(param_1);
    uVar4 = extraout_ECX_00;
    uVar5 = extraout_EDX_00;
    if ((char)uVar3 == '\0') {
      return;
    }
  }
  FUN_0085cf7c(*(int **)(*(int *)(param_1 + 0x4c) + 0x90),uVar5,uVar4,(int)(local_8 + 4));
  FUN_0085cf7c(*(int **)(*(int *)(param_1 + 0x50) + 0x90),extraout_EDX_01,puVar7,(int)(local_8 + 4))
  ;
  *(undefined1 *)(param_1 + 0x3c) = 1;
  return;
}

