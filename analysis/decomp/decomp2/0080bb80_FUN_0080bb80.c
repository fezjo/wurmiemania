// 0080bb80 FUN_0080bb80 size=75

void FUN_0080bb80(DWORD param_1,int *param_2)

{
  uint uVar1;
  CHAR local_104 [2];
  byte abStack_102 [254];
  
  uVar1 = FormatMessageA(0x3200,(LPCVOID)0x0,param_1,0,local_104,0x100,(va_list *)0x0);
  for (; (0 < (int)uVar1 && (((byte)local_104[uVar1 - 1] < 0x21 || (local_104[uVar1 - 1] == 0x2e))))
      ; uVar1 = uVar1 - 1) {
  }
  FUN_00804a24(param_2,(undefined4 *)local_104,uVar1);
  return;
}

