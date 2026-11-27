// 008779c0 FUN_008779c0 size=697

void FUN_008779c0(int param_1,int *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  undefined3 uVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined3 extraout_var_09;
  undefined3 extraout_var_10;
  undefined3 extraout_var_11;
  undefined3 extraout_var_12;
  undefined3 extraout_var_13;
  
  if (*(int *)(param_1 + 0x38) != 0) {
    FUN_008781a8(*(int *)(param_1 + 0x38),(int)param_2);
    return;
  }
  if (((*(byte *)(param_1 + 0x34) & 2) != 0) && ((*(byte *)(param_2[0x17] + 0x8d) & 1) != 0)) {
    FUN_0086eb18(param_2[0x17],CONCAT31((int3)((uint)param_2 >> 8),8));
    param_2[0x15] = param_2[0x15] + 1;
  }
  if ((*(byte *)(param_2[0x17] + 0x8d) & 1) == 0) {
    FUN_008743d8(*(int *)(param_1 + 0x18),(int)param_2,0x404);
    uVar3 = extraout_EDX_00;
  }
  else {
    FUN_00874388(*(int *)(param_1 + 0x18),(int)param_2,0x404);
    uVar3 = extraout_EDX;
  }
  iVar2 = param_2[0x17];
  uVar4 = (undefined3)((uint)uVar3 >> 8);
  if ((*(byte *)(iVar2 + 0x8c) & 0x10) == 0) {
    cVar1 = *(char *)(param_1 + 0x35);
    if (cVar1 == '\0') {
      if ((char)param_2[0x3e] == '\0') {
        iVar2 = FUN_00877738(param_1);
        FUN_00874388(iVar2,(int)param_2,0x405);
        uVar4 = extraout_var_03;
      }
      else {
        FUN_0086eadc(iVar2,CONCAT31(uVar4,4));
        uVar4 = extraout_var_02;
      }
    }
    else if (cVar1 == '\x01') {
      FUN_0086eadc(iVar2,CONCAT31(uVar4,4));
      uVar4 = extraout_var_04;
    }
    else if (cVar1 == '\x02') {
      iVar2 = FUN_00877738(param_1);
      FUN_00874388(iVar2,(int)param_2,0x405);
      uVar4 = extraout_var_05;
    }
    else {
      FUN_00804914("Assertion failure");
      uVar4 = extraout_var_06;
    }
  }
  else {
    cVar1 = *(char *)(param_1 + 0x35);
    if (cVar1 == '\0') {
      if ((char)param_2[0x3e] == '\0') {
        FUN_0086eb18(iVar2,CONCAT31(uVar4,4));
        iVar2 = FUN_00877738(param_1);
        FUN_00874388(iVar2,(int)param_2,0x405);
        uVar4 = extraout_var;
      }
    }
    else if (cVar1 != '\x01') {
      if (cVar1 == '\x02') {
        FUN_0086eb18(iVar2,CONCAT31(uVar4,4));
        iVar2 = FUN_00877738(param_1);
        FUN_00874388(iVar2,(int)param_2,0x405);
        uVar4 = extraout_var_00;
      }
      else {
        FUN_00804914("Assertion failure");
        uVar4 = extraout_var_01;
      }
    }
  }
  if (*(char *)((int)param_2 + 0xfb) == '\0') {
    switch(*(undefined1 *)(param_1 + 0x20)) {
    case 0:
      FUN_0086eb18(param_2[0x17],CONCAT31(uVar4,2));
      FUN_0086eb18(param_2[0x17],0);
      uVar4 = extraout_var_07;
      break;
    case 1:
      FUN_0086eadc(param_2[0x17],CONCAT31(uVar4,2));
      FUN_0086eadc(param_2[0x17],0);
      glBlendFunc();
      uVar4 = extraout_var_08;
      break;
    case 2:
      FUN_0086eadc(param_2[0x17],CONCAT31(uVar4,2));
      FUN_0086eadc(param_2[0x17],0);
      glBlendFunc();
      uVar4 = extraout_var_09;
      break;
    case 3:
      FUN_0086eb18(param_2[0x17],CONCAT31(uVar4,2));
      FUN_0086eadc(param_2[0x17],0);
      glAlphaFunc();
      uVar4 = extraout_var_10;
      break;
    case 4:
      FUN_0086eb18(param_2[0x17],CONCAT31(uVar4,2));
      FUN_0086eadc(param_2[0x17],0);
      glAlphaFunc();
      uVar4 = extraout_var_11;
      break;
    case 5:
      FUN_0086eadc(param_2[0x17],CONCAT31(uVar4,2));
      FUN_0086eadc(param_2[0x17],0);
      glBlendFunc();
      uVar4 = extraout_var_12;
      break;
    default:
      FUN_00804914("Assertion failure");
      uVar4 = extraout_var_13;
    }
  }
  if (((*(byte *)(param_1 + 0x34) & 1) != 0) && ((*(byte *)(param_2[0x17] + 0x8c) & 0x80) != 0)) {
    FUN_0086eb18(param_2[0x17],CONCAT31(uVar4,7));
    param_2[0x14] = param_2[0x14] + 1;
  }
  if (*(int *)(param_1 + 0x28) == 0) {
    if (*(int **)(param_1 + 0x24) != (int *)0x0) {
      FUN_008764cc(*(int **)(param_1 + 0x24),param_2);
    }
  }
  else if ((*(int *)(param_1 + 0x24) == 0) ||
          (cVar1 = FUN_00877614(*(int *)(param_1 + 0x28),0), cVar1 != '\0')) {
    iVar2 = FUN_0081a0a0(*(int *)(param_1 + 0x28));
    if (0 < iVar2) {
      FUN_008774cc(*(int *)(param_1 + 0x28));
    }
  }
  else {
    FUN_008764cc(*(int **)(param_1 + 0x24),param_2);
  }
  return;
}

