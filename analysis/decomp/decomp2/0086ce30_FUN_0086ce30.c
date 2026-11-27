// 0086ce30 FUN_0086ce30 size=49

void FUN_0086ce30(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  byte bVar4;
  
  bVar4 = 0;
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_0086c6a0);
  if ((char)uVar1 == '\0') {
    FUN_0081995c(param_1,param_2);
  }
  else {
    piVar3 = param_1 + (uint)bVar4 * -2 + 4;
    piVar2 = param_2 + (uint)bVar4 * -2 + 4;
    param_1[3] = param_2[3];
    *piVar3 = *piVar2;
    piVar3[(uint)bVar4 * -2 + 1] = piVar2[(uint)bVar4 * -2 + 1];
    (piVar3 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1] =
         (piVar2 + (uint)bVar4 * -2 + 1)[(uint)bVar4 * -2 + 1];
  }
  return;
}

