// 00820cb8 FUN_00820cb8 size=400

void FUN_00820cb8(void)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  undefined4 uStackY_30;
  undefined1 *puStackY_2c;
  int iVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int local_18;
  char *local_14;
  undefined4 *local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (int *)0x0;
  local_c = 0;
  local_10 = (undefined4 *)0x0;
  local_14 = (char *)0x0;
  local_18 = 0;
  puStack_20 = &LAB_00820eac;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  local_8 = (int *)FUN_0081574c(*(int **)(in_stack_00000004 + -0x10),
                                *(undefined4 **)(in_stack_00000004 + -8));
  if (local_8 == (int *)0x0) {
    puStackY_2c = (undefined1 *)0x820cf3;
    iVar3 = in_stack_00000004;
    FUN_008207e4();
    FUN_00821840(*(int *)(in_stack_00000004 + -4),0xd,iVar3);
  }
  else {
    uVar1 = FUN_00803d10(local_8,(int)PTR_PTR_00816b04);
    if ((char)uVar1 != '\0') {
      uVar1 = FUN_00803d10(local_8,(int)PTR_PTR_00817974);
      if (((char)uVar1 == '\0') || ((*(byte *)(local_8 + 9) & 4) != 0)) {
        local_c = *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x20);
        FUN_008049cc((int *)&local_10,*(int *)(*(int *)(in_stack_00000004 + -4) + 0x2c));
        puStackY_2c = &LAB_00820e2d;
        uStackY_30 = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStackY_30;
        FUN_00804b98(&local_18,(byte *)(*(int *)(in_stack_00000004 + -8) + 0x1a));
        FUN_00804cb4((int *)(*(int *)(in_stack_00000004 + -4) + 0x2c),3);
        if (*(char *)(in_stack_00000004 + -0x11) != '\0') {
          uVar2 = FUN_0081574c(*(int **)(*(int *)(in_stack_00000004 + -4) + 0x20),
                               *(undefined4 **)(in_stack_00000004 + -8));
          *(uint *)(*(int *)(in_stack_00000004 + -4) + 0x20) = uVar2;
        }
        FUN_00820018(*(int *)(in_stack_00000004 + -4),local_8);
        *in_FS_OFFSET = &DAT_00820ec0;
        *(undefined4 *)(*(int *)(in_stack_00000004 + -4) + 0x20) = local_c;
        FUN_00804988((int *)(*(int *)(in_stack_00000004 + -4) + 0x2c),local_10);
        return;
      }
      puStackY_2c = (undefined1 *)0x820d46;
      FUN_00820b90((int)local_8,(int *)&local_14,extraout_ECX,in_stack_00000004);
      if (local_14 != (char *)0x0) {
        puStackY_2c = (undefined1 *)0x820d5a;
        FUN_008207e4();
        FUN_0081fe34(*(int *)(in_stack_00000004 + -4),local_14);
      }
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_00820eb3;
  puStack_20 = (undefined1 *)0x820eab;
  FUN_00804958(&local_18,3);
  return;
}

