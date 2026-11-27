// 00834b68 FUN_00834b68 size=79

int FUN_00834b68(void)

{
  int iVar1;
  HWND in_stack_00000004;
  int in_stack_00000008;
  CHAR local_104 [256];
  
  GetClassNameA(in_stack_00000004,local_104,0x100);
  iVar1 = FUN_008093e8(local_104,"MS_WINHELP");
  if (iVar1 == 0) {
    *(HWND *)(in_stack_00000008 + 4) = in_stack_00000004;
    *(undefined1 *)(in_stack_00000008 + 0xc) = 1;
  }
  return -(uint)(*(char *)(in_stack_00000008 + 0xc) != '\x01');
}

