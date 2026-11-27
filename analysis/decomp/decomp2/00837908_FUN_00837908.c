// 00837908 FUN_00837908 size=122

void FUN_00837908(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  iVar1 = param_2[1];
  iVar2 = param_2[3];
  iVar3 = *(int *)(param_1 + 0xc);
  if ((iVar3 < *param_2) || (param_2[2] < iVar3)) {
    uVar4 = FUN_008378e4(*param_2 - iVar3,param_2[2] - iVar3);
  }
  else {
    uVar4 = 0;
  }
  iVar3 = *(int *)(param_1 + 0x10);
  if ((iVar3 < iVar1) || (iVar2 < iVar3)) {
    uVar5 = FUN_008378e4(iVar1 - iVar3,iVar2 - iVar3);
  }
  else {
    uVar5 = 0;
  }
  if ((uVar4 != 0) || (uVar5 != 0)) {
    OffsetRect((LPRECT)(param_1 + 0x44),-uVar4,-uVar5);
  }
  return;
}

