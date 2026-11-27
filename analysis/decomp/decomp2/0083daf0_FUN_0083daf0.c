// 0083daf0 FUN_0083daf0 size=212

undefined1 FUN_0083daf0(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int in_stack_00000004;
  
  iVar3 = *(int *)(*(int *)(in_stack_00000004 + -4) + 0x20);
  if ((iVar3 == 0) ||
     (uVar1 = FUN_0083dadc((int *)(*(int *)(in_stack_00000004 + -8) + 0x1fa),(int *)(iVar3 + 0x1fa))
     , (char)uVar1 == '\0')) {
    iVar3 = *(int *)(*(int *)(in_stack_00000004 + -8) + 0x198);
    if ((iVar3 != 0) && (iVar3 = *(int *)(iVar3 + 8), -1 < iVar3 + -1)) {
      iVar4 = 0;
      do {
        iVar2 = FUN_00819334(*(undefined4 **)(*(int *)(in_stack_00000004 + -8) + 0x198),iVar4);
        if ((*(char *)(iVar2 + 0x5b) == '\0') && (DAT_0083dbc4 != *(char *)(iVar2 + 0x61))) {
          return 1;
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
    iVar3 = *(int *)(*(int *)(in_stack_00000004 + -8) + 0x19c);
    if ((iVar3 != 0) && (iVar3 = *(int *)(iVar3 + 8), -1 < iVar3 + -1)) {
      iVar4 = 0;
      do {
        iVar2 = FUN_00819334(*(undefined4 **)(*(int *)(in_stack_00000004 + -8) + 0x19c),iVar4);
        if ((*(char *)(iVar2 + 0x5b) == '\0') && (DAT_0083dbc4 != *(char *)(iVar2 + 0x61))) {
          return 1;
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + -1;
      } while (iVar3 != 0);
    }
  }
  return 0;
}

