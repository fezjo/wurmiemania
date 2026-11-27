// 00859d44 FUN_00859d44 size=78

void FUN_00859d44(int param_1,char param_2)

{
  int iVar1;
  undefined3 in_register_00000009;
  
  if (param_2 != *(char *)(param_1 + 0x88)) {
    *(char *)(param_1 + 0x88) = param_2;
    if (param_2 == '\0') {
      FUN_00803b84(*(int **)(param_1 + 0x84));
      *(undefined4 *)(param_1 + 0x84) = 0;
    }
    else {
      iVar1 = (**(code **)(PTR_PTR_008c2d50 + 0x2c))
                        (PTR_PTR_008c2d50,CONCAT31(in_register_00000009,1),param_1);
      *(int *)(param_1 + 0x84) = iVar1;
      FUN_0083a24c(iVar1,*(int *)(param_1 + 0x5c));
    }
  }
  return;
}

