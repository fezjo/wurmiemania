// 0083fde4 FUN_0083fde4 size=58

void FUN_0083fde4(int *param_1)

{
  bool bVar1;
  undefined4 uVar2;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar3;
  undefined4 uVar4;
  
  FUN_0083bc68(param_1);
  bVar1 = FUN_00840b60((int)param_1);
  uVar3 = extraout_var;
  if (bVar1) {
    uVar4 = 0;
    uVar2 = FUN_00824e5c(param_1[0x1a]);
    FUN_0083b254((int)param_1,0x30,uVar2,uVar4);
    uVar3 = extraout_var_00;
  }
  FUN_0083d618((int)param_1,CONCAT22(uVar3,0xb008));
  return;
}

