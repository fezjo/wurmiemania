// 008769d0 FUN_008769d0 size=115

undefined4 FUN_008769d0(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  if (((int *)param_1[6])[2] == 0) {
    FUN_0086e3d4((int *)param_1[6]);
    if (*(int *)(param_1[6] + 8) == 0) {
      FUN_00804914("Assertion failure");
    }
  }
  iVar1 = (**(code **)(*(int *)param_1[9] + 0x24))();
  if ((iVar1 != 0x8513) || (*PTR_DAT_008c4054 != '\0')) {
    uVar3 = *(undefined4 *)(param_1[6] + 8);
    iVar2 = iVar1;
    glBindTexture();
    (**(code **)(*param_1 + 0x1c))(param_1,iVar1,*param_1,iVar2,uVar3);
  }
  uVar3 = *(undefined4 *)(param_1[6] + 8);
  *(undefined1 *)((int)param_1 + 0x21) = DAT_00876a94;
  return uVar3;
}

