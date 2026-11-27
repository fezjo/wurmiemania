// 00878648 FUN_00878648 size=270

void FUN_00878648(int param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)(param_1 + 0x70) != '\0') {
    return;
  }
  *(undefined1 *)(param_1 + 0x70) = 1;
  puStack_1c = &LAB_00878750;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  iVar5 = *(int *)(*(int *)(param_1 + 0xc) + 8);
  if (-1 < iVar5 + -1) {
    iVar4 = 0;
    do {
      piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar4);
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008736f0);
      if ((char)uVar2 == '\0') {
        uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_008738fc);
        if ((char)uVar2 == '\0') {
          uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0086c1dc);
          if ((char)uVar2 == '\0') {
            uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0086c34c);
            if ((char)uVar2 != '\0') {
              piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar4);
              (**(code **)(*piVar1 + 0x34))(piVar1,param_1);
            }
          }
          else {
            piVar1 = (int *)FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar4);
            (**(code **)(*piVar1 + 0x10))(piVar1,param_1);
          }
        }
        else {
          iVar3 = FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar4);
          FUN_00878648(iVar3);
        }
      }
      else {
        iVar3 = FUN_00819334(*(undefined4 **)(param_1 + 0xc),iVar4);
        FUN_00877e94(iVar3);
      }
      iVar4 = iVar4 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = uStack_20;
  *(undefined1 *)(param_1 + 0x70) = 0;
  return;
}

