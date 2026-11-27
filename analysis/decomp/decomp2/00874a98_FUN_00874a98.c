// 00874a98 FUN_00874a98 size=196

void FUN_00874a98(int *param_1,int *param_2)

{
  undefined4 uVar1;
  int *piVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  
  if (param_2 == (int *)0x0) {
    FUN_0081995c(param_1,(undefined4 *)0x0);
  }
  else {
    uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_008726e8);
    if ((char)uVar1 == '\0') {
      uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00823a9c);
      if ((char)uVar1 == '\0') {
        uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00823bf0);
        if ((char)uVar1 == '\0') {
          uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_00870f58);
          if ((char)uVar1 == '\0') {
            FUN_0081995c(param_1,param_2);
            return;
          }
          piVar2 = FUN_008717ac((int)param_2,extraout_EDX_03,extraout_ECX_03);
          piVar3 = (int *)FUN_00874c5c((int)param_1,extraout_EDX_04,extraout_ECX_04);
          FUN_00827c68(piVar3,piVar2);
          FUN_00803b84(piVar2);
        }
        else {
          piVar2 = (int *)FUN_00874c5c((int)param_1,extraout_EDX_02,extraout_ECX_02);
          (**(code **)(*piVar2 + 8))(piVar2,param_2);
        }
      }
      else {
        piVar2 = (int *)FUN_00874c5c((int)param_1,extraout_EDX_01,extraout_ECX_01);
        (**(code **)(*piVar2 + 8))(piVar2,param_2);
      }
    }
    else {
      uVar1 = FUN_00874c5c((int)param_2,extraout_EDX,extraout_ECX);
      piVar2 = (int *)FUN_00874c5c((int)param_1,extraout_EDX_00,extraout_ECX_00);
      (**(code **)(*piVar2 + 8))(piVar2,uVar1);
    }
  }
  return;
}

