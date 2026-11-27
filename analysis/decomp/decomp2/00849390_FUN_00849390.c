// 00849390 FUN_00849390 size=92

undefined4 FUN_00849390(int *param_1,undefined *param_2)

{
  int iVar1;
  int iVar2;
  PCNZCH pCVar3;
  PCNZCH pCVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  iVar1 = FUN_00804bf4(*param_1);
  iVar2 = FUN_00804bf4((int)param_2);
  if (iVar2 <= iVar1) {
    iVar1 = FUN_00804bf4((int)param_2);
    pCVar3 = FUN_00804df4(param_2);
    pCVar4 = FUN_00804df4((undefined *)*param_1);
    iVar1 = FUN_00808ae8(pCVar4,pCVar3,iVar1);
    if (iVar1 == 0) {
      uVar5 = 1;
      iVar1 = FUN_00804bf4((int)param_2);
      FUN_00804e94(param_1,1,iVar1);
    }
  }
  return uVar5;
}

