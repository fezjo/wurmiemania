// 00882644 FUN_00882644 size=317

void FUN_00882644(int param_1,int *param_2,int param_3,int *param_4,char param_5)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int local_c;
  
  FUN_0088250c(param_1,param_2,param_3,(int *)0x0);
  FUN_0086b940();
  FUN_0086b9fc();
  if (*(short *)(param_1 + 0x18a) != 0) {
    (**(code **)(param_1 + 0x188))(*(undefined4 *)(param_1 + 0x18c),param_1);
  }
  if (*(short *)(param_1 + 0x182) != 0) {
    piVar1 = *(int **)(param_1 + 4);
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00817974);
    if (((char)uVar2 != '\0') && ((*(byte *)(piVar1 + 7) & 0x10) == 0)) {
      (**(code **)(param_1 + 0x180))(*(undefined4 *)(param_1 + 0x184),param_1);
    }
  }
  iVar3 = *(int *)(param_1 + 0x130);
  if ((iVar3 != 0) && (*(int *)(iVar3 + 0x5c) != 0)) {
    iVar3 = *(int *)(iVar3 + 0x5c);
    glGetIntegerv();
    FUN_008814a0(iVar3,local_c);
    if (*(char *)(param_1 + 0x10d) == '\0') {
      glDisable();
    }
    else {
      glEnable();
      FUN_008818bc(*(int *)(param_1 + 0x128));
    }
    FUN_00881000(iVar3,param_1,param_2[2],param_4,param_5,param_2[3]);
  }
  if (*(short *)(param_1 + 0x192) != 0) {
    piVar1 = *(int **)(param_1 + 4);
    uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00817974);
    if (((char)uVar2 != '\0') && ((*(byte *)(piVar1 + 7) & 0x10) == 0)) {
      (**(code **)(param_1 + 400))(*(undefined4 *)(param_1 + 0x194),param_1);
    }
  }
  iVar3 = FUN_00805a60(*(int *)(param_1 + 0xa8));
  if (iVar3 != 0) {
    FUN_00804914("Unbalance Push/PopModelViewMatrix.");
  }
  return;
}

