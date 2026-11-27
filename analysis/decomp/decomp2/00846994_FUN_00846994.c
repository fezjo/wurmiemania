// 00846994 FUN_00846994 size=38

undefined4 FUN_00846994(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x90) == 0) {
    uVar1 = FUN_00803b54((int *)PTR_PTR_00845a00,'\x01',param_3);
    *(undefined4 *)(param_1 + 0x90) = uVar1;
  }
  return *(undefined4 *)(param_1 + 0x90);
}

