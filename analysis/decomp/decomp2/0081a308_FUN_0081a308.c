// 0081a308 FUN_0081a308 size=81

void FUN_0081a308(int *param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  
  (**(code **)(*param_1 + 0x14))(param_1,param_2,1);
  iVar1 = FUN_0081941c((undefined4 *)param_1[2]);
  if (param_2 == iVar1) {
    FUN_008191d4((int *)param_1[2],((int *)param_1[2])[2] + -1);
    uVar2 = extraout_ECX;
  }
  else {
    FUN_008194d0((int *)param_1[2],param_2);
    uVar2 = extraout_ECX_00;
  }
  *(undefined4 *)(param_2 + 4) = 0;
  FUN_00819c50(param_1,param_2,CONCAT31((int3)((uint)uVar2 >> 8),1));
  FUN_00819fec(param_1);
  return;
}

