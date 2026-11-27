// 0083a468 FUN_0083a468 size=139

undefined1 FUN_0083a468(void)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  BOOL BVar4;
  int in_stack_00000004;
  RECT local_28;
  tagRECT local_15;
  undefined1 local_5;
  
  local_5 = 1;
  puVar1 = *(undefined4 **)(*(int *)(*(int *)(in_stack_00000004 + -4) + 0x30) + 0x198);
  iVar2 = FUN_00819390((int)puVar1,*(int *)(in_stack_00000004 + -4));
  do {
    do {
      if (iVar2 < 1) {
        return 0;
      }
      iVar2 = iVar2 + -1;
      iVar3 = FUN_00819334(puVar1,iVar2);
    } while ((*(char *)(iVar3 + 0x57) == '\0') || ((*(byte *)(iVar3 + 0x50) & 0x40) == 0));
    FUN_00839a5c(iVar3,&local_28.left);
    IntersectRect(&local_15,(RECT *)(in_stack_00000004 + -0x14),&local_28);
    BVar4 = EqualRect(&local_15,(RECT *)(in_stack_00000004 + -0x14));
  } while (BVar4 == 0);
  return local_5;
}

