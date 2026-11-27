// 00877808 FUN_00877808 size=49

bool FUN_00877808(int param_1)

{
  int iVar1;
  int iVar2;
  
  for (iVar2 = 0; (param_1 != 0 && (iVar2 < 0x10)); iVar2 = iVar2 + 1) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x18) + 0x2c);
    if (iVar1 == 0) {
      param_1 = 0;
    }
    else {
      param_1 = FUN_00878be4(*(int *)(iVar1 + 0x34),*(uint **)(*(int *)(param_1 + 0x18) + 0x30));
    }
  }
  return 0xf < iVar2;
}

