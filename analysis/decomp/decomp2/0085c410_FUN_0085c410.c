// 0085c410 FUN_0085c410 size=199

void FUN_0085c410(int param_1,int param_2)

{
  int iVar1;
  
  *(undefined4 *)(param_1 + 0x50) = 0x14;
  *(undefined4 *)(param_1 + 0x54) = *(undefined4 *)(param_2 + 0x10);
  if (*(int *)(param_2 + 0x44) < 0) {
    *(int *)(param_1 + 0x58) = *(int *)(param_2 + 0x14) * 1000;
  }
  else {
    iVar1 = FUN_0085b6ac(*(int *)(param_2 + 0x14),*(int *)(param_2 + 0x44));
    *(int *)(param_1 + 0x58) = iVar1 * 1000;
  }
  if (*(int *)(param_2 + 0x44) < 0) {
    *(undefined4 *)(param_1 + 0x5c) = 0;
    *(undefined4 *)(param_1 + 0x60) = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0x5c) = *(undefined4 *)(param_2 + 0x2c);
    iVar1 = FUN_0085b6ac(*(int *)(param_2 + 0x30),*(int *)(param_2 + 0x44));
    *(int *)(param_1 + 0x60) = iVar1 * 1000;
  }
  FUN_0080315c((undefined4 *)(param_1 + 0x10),0x38,0);
  *(undefined4 *)(param_1 + 0x10) = 0x38;
  *(undefined4 *)(param_1 + 0x14) = 0x12;
  iVar1 = FUN_0085c3f0(*(int *)(param_2 + 0x44));
  *(int *)(param_1 + 0x18) = iVar1;
  *(undefined4 *)(param_1 + 0x1c) = 0;
  *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(param_2 + 0x40);
  *(undefined4 *)(param_1 + 0x24) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x28) = 0;
  *(undefined4 *)(param_1 + 0x2c) = *(undefined4 *)(param_1 + 0xc);
  *(int *)(param_1 + 0x30) = param_1 + 4;
  *(int *)(param_1 + 0x34) = param_1 + 0x48;
  *(int *)(param_1 + 0x38) = param_1 + 0x50;
  return;
}

