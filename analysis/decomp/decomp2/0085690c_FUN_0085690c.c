// 0085690c FUN_0085690c size=60

undefined4 FUN_0085690c(void)

{
  int iVar1;
  undefined4 uVar2;
  int in_stack_00000004;
  
  if ((*(int *)(in_stack_00000004 + 0x250) == 0) ||
     (iVar1 = (**(code **)**(undefined4 **)(in_stack_00000004 + 0x250))(), iVar1 != 0)) {
    uVar2 = FUN_0082221c();
    return uVar2;
  }
  return 0;
}

