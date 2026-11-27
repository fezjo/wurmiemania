// 00827bd4 FUN_00827bd4 size=98

void FUN_00827bd4(int *param_1,int param_2)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 extraout_ECX;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  
  piVar1 = (int *)param_1[3];
  uVar2 = FUN_00803d10(piVar1,param_2);
  if ((char)uVar2 == '\0') {
    FUN_00803b84(piVar1);
    param_1[3] = 0;
    iVar3 = (**(code **)(param_2 + 0x48))(param_2,1);
    param_1[3] = iVar3;
    *(int **)(iVar3 + 0x14) = param_1;
    uVar2 = FUN_00803d98(param_1,CONCAT22(extraout_var,0xfffd));
    *(undefined4 *)(iVar3 + 0x10) = uVar2;
    *(int **)(iVar3 + 0x1c) = param_1;
    uVar2 = FUN_00803d98(param_1,CONCAT22(extraout_var_00,0xfffc));
    *(undefined4 *)(iVar3 + 0x18) = uVar2;
    FUN_00803d80(param_1,param_1,extraout_ECX);
  }
  return;
}

