// 0085a554 FUN_0085a554 size=93

void FUN_0085a554(undefined *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 *puVar1;
  undefined *puVar2;
  undefined4 uVar3;
  
  if (param_1 == (undefined *)0x0) {
    param_1 = PTR_PTR_008c2d50;
  }
  puVar1 = *(undefined4 **)(*(int *)(param_4 + -4) + 0x84);
  if ((puVar1 == (undefined4 *)0x0) ||
     (puVar2 = (undefined *)FUN_00803acc(puVar1), param_1 != puVar2)) {
    FUN_00803b84(*(int **)(*(int *)(param_4 + -4) + 0x84));
    uVar3 = (**(code **)(param_1 + 0x2c))(param_1,1,*(undefined4 *)(param_4 + -4));
    *(undefined4 *)(*(int *)(param_4 + -4) + 0x84) = uVar3;
    return;
  }
  return;
}

