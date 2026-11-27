// 0084e3e0 FUN_0084e3e0 size=230

void FUN_0084e3e0(int *param_1,int param_2,undefined4 *param_3,ushort param_4)

{
  bool bVar1;
  int *piVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 local_19;
  undefined4 uStack_15;
  undefined4 uStack_11;
  undefined4 uStack_d;
  char local_9;
  int *local_8;
  
  local_19 = *param_3;
  uStack_15 = param_3[1];
  uStack_11 = param_3[2];
  uStack_d = param_3[3];
  if ((*(int *)PTR_DAT_008c3cbc < 5) &&
     ((*(int *)PTR_DAT_008c3cbc != 4 || (*(int *)PTR_DAT_008c3f28 < 1)))) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  local_8 = param_1;
  piVar2 = (int *)FUN_00803d80(param_1,param_2,param_3);
  uVar3 = FUN_00803d10(piVar2,(int)PTR_PTR_00848a1c);
  local_9 = (char)uVar3;
  if (((param_4 & 1) == 0) || ((local_9 != '\0' && ((local_9 == '\0' || (bVar1)))))) {
    if ((bVar1) && ((param_4 & 0x80) != 0)) {
      FUN_00825614(*(int **)(param_2 + 0x14),0xff000004);
      FUN_00824e48(*(int **)(param_2 + 0xc),-0xffffef,extraout_ECX_00);
      uVar4 = extraout_var_00;
    }
    else {
      FUN_00825614(*(int **)(param_2 + 0x14),0xff000004);
      FUN_00824e48(*(int **)(param_2 + 0xc),-0xfffff9,extraout_ECX_01);
      uVar4 = extraout_var_01;
    }
  }
  else {
    FUN_00825614(*(int **)(param_2 + 0x14),0xff00000d);
    FUN_00824e48(*(int **)(param_2 + 0xc),-0xfffff2,extraout_ECX);
    uVar4 = extraout_var;
  }
  (**(code **)(*local_8 + 0x30))
            (local_8,param_2,&local_19,CONCAT31((int3)(CONCAT22(uVar4,param_4) >> 8),local_9),
             CONCAT22(uVar4,param_4));
  return;
}

