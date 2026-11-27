// 00885a9c FUN_00885a9c size=86

void FUN_00885a9c(char param_1)

{
  int iVar1;
  
  if (*PTR_DAT_008c3b58 != '\0') {
    iVar1 = (**(code **)PTR_DAT_008c3d34)();
    if (param_1 == '\0') {
      if (iVar1 != 1) {
        (**(code **)PTR_DAT_008c3c28)();
      }
    }
    else if (param_1 == '\x01') {
      if (iVar1 != 0) {
        (**(code **)PTR_DAT_008c3c28)();
      }
    }
    else {
      FUN_00804914("Assertion failure");
    }
  }
  return;
}

