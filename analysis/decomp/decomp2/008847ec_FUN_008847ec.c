// 008847ec FUN_008847ec size=65

bool FUN_008847ec(void)

{
  bool bVar1;
  int in_stack_00000004;
  tagPIXELFORMATDESCRIPTOR local_2c;
  
  bVar1 = false;
  if (*(int *)(in_stack_00000004 + -4) != 0) {
    local_2c.nSize = 0x28;
    local_2c.nVersion = 1;
    DescribePixelFormat(*(HDC *)(in_stack_00000004 + -8),*(int *)(in_stack_00000004 + -4),0x28,
                        &local_2c);
    bVar1 = ((byte)local_2c.dwFlags & 0x40) == 0;
  }
  return bVar1;
}

