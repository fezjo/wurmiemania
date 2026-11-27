// 008523e8 FUN_008523e8 size=266

void FUN_008523e8(int *param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  char cVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  
  cVar5 = (char)param_3;
  FUN_0083958c(param_1,(int)param_2,cVar5);
  if (cVar5 == '\0') {
    uVar2 = FUN_00803d10(param_2,(int)PTR_PTR_00845924);
    if ((char)uVar2 == '\0') {
      if (((((*(byte *)(param_1 + 7) & 1) == 0) && (param_1[0x92] == 0)) &&
          (param_1 == (int *)param_2[1])) &&
         (uVar2 = FUN_00803d10(param_2,(int)PTR_PTR_00848a1c), (char)uVar2 != '\0')) {
        FUN_00853a4c(param_1,param_2);
      }
    }
    else {
      if (param_1[0xbc] == 0) {
        iVar3 = FUN_00803b54((int *)PTR_PTR_008169f4,'\x01',extraout_ECX_00);
        param_1[0xbc] = iVar3;
      }
      FUN_00819188((int *)param_1[0xbc],(int)param_2);
    }
  }
  else if (cVar5 == '\x01') {
    piVar1 = (int *)param_1[0xbc];
    uVar2 = extraout_ECX;
    if ((piVar1 == (int *)0x0) ||
       (uVar4 = FUN_00803d10(param_2,(int)PTR_PTR_00845924), uVar2 = extraout_ECX_01,
       (char)uVar4 == '\0')) {
      if (param_2 == (int *)param_1[0x92]) {
        FUN_00853a4c(param_1,(int *)0x0);
        uVar2 = extraout_ECX_02;
      }
      if (param_2 == (int *)param_1[0x96]) {
        FUN_00853a24(param_1,0,uVar2);
        uVar2 = extraout_ECX_03;
      }
      if (param_2 == (int *)param_1[0x98]) {
        FUN_00853a00((int)param_1,(int *)0x0,uVar2);
      }
    }
    else {
      FUN_008194d0(piVar1,(int)param_2);
    }
  }
  if (param_1[0x94] != 0) {
    (**(code **)(*(int *)param_1[0x94] + 0x10))((int *)param_1[0x94],param_2,param_3);
  }
  return;
}

