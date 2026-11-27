// 00808a98 FUN_00808a98 size=56

int FUN_00808a98(undefined *param_1,undefined *param_2)

{
  int iVar1;
  PCNZCH lpString2;
  int cchCount1;
  PCNZCH lpString1;
  
  iVar1 = FUN_00804bf4((int)param_2);
  lpString2 = FUN_00804df4(param_2);
  cchCount1 = FUN_00804bf4((int)param_1);
  lpString1 = FUN_00804df4(param_1);
  iVar1 = CompareStringA(0x400,1,lpString1,cchCount1,lpString2,iVar1);
  return iVar1 + -2;
}

