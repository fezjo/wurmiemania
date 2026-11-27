// 00831c28 FUN_00831c28 size=46

void FUN_00831c28(int param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (*(int *)(param_1 + 8 + (uVar1 & 0x7f) * 4) != 0) {
      (**(code **)PTR_DAT_008c3dcc)();
      *(undefined4 *)(param_1 + 8 + (uVar1 & 0x7f) * 4) = 0;
    }
    uVar1 = uVar1 + 1;
  } while ((char)uVar1 != '\x18');
  return;
}

