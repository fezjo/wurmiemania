// 0088b5dc FUN_0088b5dc size=65

void FUN_0088b5dc(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00803d10(param_2,(int)PTR_PTR_008874e0);
    if ((char)uVar1 != '\0') {
      *(char *)(param_1 + 0x26) = (char)param_2[0x26];
      *(undefined1 *)((int)param_1 + 0x99) = *(undefined1 *)((int)param_2 + 0x99);
    }
  }
  FUN_0087f2f8(param_1,param_2);
  return;
}

