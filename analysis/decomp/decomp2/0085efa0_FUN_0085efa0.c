// 0085efa0 FUN_0085efa0 size=108

int FUN_0085efa0(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar1 = param_2 - param_3 >> 1;
  if (iVar1 < 0) {
    iVar1 = iVar1 + (uint)((param_2 - param_3 & 1U) != 0);
  }
  uVar3 = param_1 - iVar1;
  iVar2 = (iVar1 * param_5) / 100;
  iVar1 = iVar1 - iVar2;
  if ((iVar1 != 0) && (iVar2 < (int)((uVar3 ^ (int)uVar3 >> 0x1f) - ((int)uVar3 >> 0x1f)))) {
    if ((int)uVar3 < 1) {
      iVar4 = MulDiv(iVar2 + uVar3,param_4,iVar1);
    }
    else {
      iVar4 = MulDiv(uVar3 - iVar2,param_4,iVar1);
    }
  }
  return iVar4;
}

