// 0087d92c FUN_0087d92c size=352

void FUN_0087d92c(int *param_1,int *param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  int *piVar3;
  int iVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  int iStack_18;
  int iStack_14;
  
  uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_0087a1f8);
  if ((char)uVar1 == '\0') {
    FUN_0081995c(param_1,param_2);
  }
  else {
    FUN_0087ccc4(param_1);
    *(char *)(param_1 + 0x19) = (char)param_2[0x19];
    FUN_0087d1b4((int)param_2);
    FUN_0087ea88(param_1,(undefined4 *)param_2[0xe]);
    *(char *)(param_1 + 0x1b) = (char)param_2[0x1b];
    *(undefined1 *)((int)param_1 + 0x75) = *(undefined1 *)((int)param_2 + 0x75);
    *(undefined1 *)((int)param_1 + 0x76) = *(undefined1 *)((int)param_2 + 0x76);
    (**(code **)(*(int *)param_1[0x1c] + 8))((int *)param_1[0x1c],param_2[0x1c]);
    FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
    FUN_0087ec50(param_1,param_2[0x17]);
    if (param_1[0x17] != 0) {
      FUN_00880ea8(param_1[0x17]);
    }
    if ((param_2[0x18] != 0) && (iStack_14 = *(int *)(param_2[0x18] + 0xc), -1 < iStack_14 + -1)) {
      iStack_18 = 0;
      do {
        puVar2 = (undefined4 *)FUN_00868d20(param_2[0x18],iStack_18);
        uVar1 = FUN_00803acc(puVar2);
        piVar3 = (int *)FUN_00803d80(param_1,uVar1,extraout_ECX_00);
        (**(code **)(*piVar3 + 8))(piVar3,puVar2);
        iStack_18 = iStack_18 + 1;
        iStack_14 = iStack_14 + -1;
      } while (iStack_14 != 0);
    }
    if ((int *)param_1[0x17] != (int *)0x0) {
      FUN_00880eac((int *)param_1[0x17]);
    }
    param_1[0x1e] = param_2[0x1e];
    param_1[0x1f] = param_2[0x1f];
    if (param_2[0x20] == 0) {
      FUN_0080de98(param_1 + 0x20);
    }
    else {
      iVar4 = FUN_0087ebe8(param_2);
      piVar3 = (int *)FUN_0087ebe8(param_1);
      (**(code **)(*piVar3 + 8))(piVar3,iVar4);
    }
    if (param_2[0x21] == 0) {
      FUN_0080de98(param_1 + 0x21);
    }
    else {
      iVar4 = FUN_0087ec28(param_2);
      piVar3 = (int *)FUN_0087ec28(param_1);
      (**(code **)(*piVar3 + 8))(piVar3,iVar4);
    }
    param_1[3] = param_2[3];
    param_1[0x23] = param_2[0x23];
  }
  return;
}

