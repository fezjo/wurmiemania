// 00817df4 FUN_00817df4 size=109

int FUN_00817df4(undefined4 param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (param_2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = FUN_00817d94(param_2,param_4);
  }
  if (param_3 == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = FUN_00817d94(param_3,param_4);
  }
  if (iVar1 == 0) {
    if (iVar2 == 0) {
      param_3 = 0;
    }
  }
  else if (iVar2 == 0) {
    param_3 = param_2;
  }
  else {
    uVar3 = thunk_FUN_00803db4(iVar1,iVar2);
    if ((char)uVar3 != '\0') {
      param_3 = param_2;
    }
  }
  return param_3;
}

