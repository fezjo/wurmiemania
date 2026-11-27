// 008203c4 FUN_008203c4 size=172

void FUN_008203c4(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int iVar3;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int *local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (undefined4 *)0x0;
  local_c = (int *)0x0;
  puStack_18 = &LAB_00820470;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (*(char *)(*(int *)(in_stack_00000004 + 8) + -9) != '\0') {
    FUN_008160fc(*(int **)(*(int *)(in_stack_00000004 + 8) + -0x10),
                 *(int *)(*(int *)(in_stack_00000004 + 8) + -8),&local_8);
    if (*(undefined4 **)(in_stack_00000004 + -4) != local_8) {
      FUN_008062d4((int *)&local_c);
      uVar1 = FUN_0080dea8(local_8);
      if ((char)uVar1 != '\0') {
        iVar3 = *(int *)(in_stack_00000004 + 8);
        iVar2 = (**(code **)(*local_c + 0xc))();
        FUN_008202ac(iVar2,*(int *)(in_stack_00000004 + -8),extraout_ECX,iVar3);
      }
    }
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00820477;
  puStack_18 = (undefined1 *)0x820467;
  FUN_008062d4((int *)&local_c);
  puStack_18 = (undefined1 *)0x82046f;
  FUN_008062d4(&local_8);
  return;
}

