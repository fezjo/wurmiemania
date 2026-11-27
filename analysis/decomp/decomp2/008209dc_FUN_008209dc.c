// 008209dc FUN_008209dc size=180

void FUN_008209dc(void)

{
  char cVar1;
  uint uVar2;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  int in_stack_00000004;
  int iVar3;
  undefined4 uStack_18;
  undefined1 *puStack_14;
  undefined1 *puStack_10;
  undefined4 local_8;
  
  puStack_10 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = (char *)0x0;
  puStack_14 = &LAB_00820a90;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  uVar2 = FUN_0081574c(*(int **)(in_stack_00000004 + -0x10),*(undefined4 **)(in_stack_00000004 + -8)
                      );
  iVar3 = in_stack_00000004;
  FUN_008207e4();
  cVar1 = **(char **)(in_stack_00000004 + -0xc);
  if (cVar1 == '\x01') {
    FUN_008208cc(*(int *)**(undefined4 **)(in_stack_00000004 + -8),uVar2,iVar3,in_stack_00000004);
  }
  else if (cVar1 == '\x02') {
    FUN_0081f6e8(*(int *)(in_stack_00000004 + -4),uVar2);
  }
  else if (cVar1 == '\x03') {
    FUN_008154d0(*(char **)(in_stack_00000004 + -0xc),uVar2,&local_8);
    FUN_0081fe34(*(int *)(in_stack_00000004 + -4),local_8);
  }
  else if (cVar1 == '\x06') {
    FUN_00820838(uVar2,extraout_EDX,iVar3,in_stack_00000004);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &LAB_00820a97;
  puStack_14 = (undefined1 *)0x820a8f;
  FUN_00804934(&local_8);
  return;
}

