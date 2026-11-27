// 00834bc4 FUN_00834bc4 size=79

int FUN_00834bc4(void)

{
  int iVar1;
  HWND in_stack_00000004;
  int in_stack_00000008;
  CHAR local_104 [256];
  
  GetClassNameA(in_stack_00000004,local_104,0x100);
  iVar1 = FUN_008093c4(local_104,"#32770");
  if (iVar1 == 0) {
    *(undefined1 *)(in_stack_00000008 + 0xd) = 1;
    *(HWND *)(in_stack_00000008 + 8) = in_stack_00000004;
  }
  return -(uint)(*(char *)(in_stack_00000008 + 0xd) != '\x01');
}

