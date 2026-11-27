// 00839c2c FUN_00839c2c size=46

void FUN_00839c2c(int *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  for (; param_1 != (int *)0x0; param_1 = (int *)param_1[0xc]) {
    uVar1 = FUN_00803d10(param_1,(int)PTR_PTR_0084f0ac);
    if ((char)uVar1 != '\0') {
      FUN_00854ac0((int)param_1,param_2);
    }
  }
  return;
}

