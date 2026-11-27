// 0087e378 FUN_0087e378 size=131

void FUN_0087e378(int *param_1,int *param_2,char param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 extraout_ECX;
  
  if ((param_1[0x18] != 0) && (param_1 == (int *)param_2[0x16])) {
    if (param_1[0x17] != 0) {
      FUN_00880d38(param_1[0x17],param_2);
    }
    if (param_1 == (int *)param_2[1]) {
      FUN_00821c9c(param_1,(int)param_2);
    }
    FUN_00868dc4(param_1[0x18],(int)param_2);
    param_2[0x16] = 0;
    if (param_3 == '\0') {
      (**(code **)(*param_1 + 0x34))(param_1,param_1);
    }
    else {
      (**(code **)(*param_1 + 0x5c))();
      while( true ) {
        iVar2 = FUN_0087d104((int)param_2);
        if (iVar2 < 1) break;
        piVar1 = (int *)FUN_0087d0e4((int)param_2,0);
        FUN_00803d80(piVar1,param_1,extraout_ECX);
      }
      (**(code **)(*param_1 + 0x60))();
    }
  }
  return;
}

