// 0080b3d8 FUN_0080b3d8 size=55

undefined4 FUN_0080b3d8(int param_1,int *param_2,char param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  FUN_0080b294(param_1,param_2);
  iVar1 = FUN_00804bf4(param_1);
  if ((*param_2 <= iVar1) && (*(char *)(param_1 + -1 + *param_2) == param_3)) {
    *param_2 = *param_2 + 1;
    uVar2 = 1;
  }
  return uVar2;
}

