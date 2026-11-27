// 0087164c FUN_0087164c size=272

void FUN_0087164c(int param_1,int *param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  int iVar5;
  uint *puVar6;
  int iStack_14;
  
  uVar1 = FUN_0082a384((int)param_2);
  if ((char)uVar1 != '\a') {
    FUN_00804914("Assertion failure");
  }
  uVar2 = (**(code **)(*param_2 + 0x2c))();
  if ((uVar2 & 3) != 0) {
    FUN_00804914("Assertion failure");
  }
  uVar1 = (**(code **)(*param_2 + 0x2c))();
  *(undefined4 *)(param_1 + 8) = uVar1;
  iVar3 = (**(code **)(*param_2 + 0x20))();
  *(int *)(param_1 + 0xc) = iVar3;
  iVar3 = *(int *)(param_1 + 8) * iVar3 * 4;
  *(int *)(param_1 + 0x10) = iVar3;
  FUN_0080277c((int *)(param_1 + 4),iVar3);
  if (0 < *(int *)(param_1 + 0xc)) {
    iVar5 = *(int *)(param_1 + 0xc) + -1;
    iVar3 = *(int *)(param_1 + 8) * 4 * iVar5;
    puVar6 = (uint *)(*(int *)(param_1 + 4) + iVar3);
    if (*(char *)(param_1 + 0x14) == '\0') {
      puVar4 = (uint *)FUN_00870ed8(param_2,0,iVar3);
      if (*(int *)(param_1 + 0xc) < 2) {
        iStack_14 = 0;
      }
      else {
        iStack_14 = FUN_00870ed8(param_2,1,extraout_ECX_00);
        iStack_14 = iStack_14 - (int)puVar4;
      }
    }
    else {
      puVar4 = (uint *)FUN_00870ed8(param_2,iVar5,iVar3);
      if (*(int *)(param_1 + 0xc) < 2) {
        iStack_14 = 0;
      }
      else {
        iStack_14 = FUN_00870ed8(param_2,*(int *)(param_1 + 0xc) + -2,extraout_ECX);
        iStack_14 = iStack_14 - (int)puVar4;
      }
    }
    iVar3 = *(int *)(param_1 + 0xc);
    if (-1 < iVar3 + -1) {
      do {
        FUN_008712a0(puVar4,puVar6,*(int *)(param_1 + 8));
        puVar6 = puVar6 + -*(int *)(param_1 + 8);
        puVar4 = (uint *)((int)puVar4 + iStack_14);
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  return;
}

