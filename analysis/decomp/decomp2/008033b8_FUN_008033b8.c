// 008033b8 FUN_008033b8 size=46

void FUN_008033b8(undefined *param_1)

{
  uint uVar1;
  
  while( true ) {
    uVar1 = FUN_008031fc(param_1);
    if ((char)uVar1 == '\n') {
      return;
    }
    if ((char)(uVar1 >> 8) == '\x1a') break;
    if ((char)uVar1 == '\r') {
      uVar1 = FUN_008031fc(param_1);
      if (((char)uVar1 == '\n') || ((char)(uVar1 >> 8) == '\x1a')) {
        return;
      }
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
    }
  }
  return;
}

