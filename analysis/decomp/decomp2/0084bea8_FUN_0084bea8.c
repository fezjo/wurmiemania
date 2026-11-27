// 0084bea8 FUN_0084bea8 size=87

void FUN_0084bea8(int *param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  int *piVar1;
  undefined4 uVar2;
  
  if ((param_4 != '\0') && ((param_1[0xd] != 0 || (param_1[0x1b] != 0)))) {
    FUN_00849f08(param_1);
  }
  if ((int *)param_1[0x19] == (int *)0x0) {
    piVar1 = (int *)param_1[1];
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00848a1c);
    if ((char)uVar2 != '\0') {
      FUN_0084db80(piVar1);
    }
  }
  else {
    FUN_0084bea8((int *)param_1[0x19],param_1,param_3,'\0');
  }
  return;
}

