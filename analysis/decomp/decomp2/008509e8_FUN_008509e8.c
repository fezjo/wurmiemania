// 008509e8 FUN_008509e8 size=39

int * FUN_008509e8(int *param_1)

{
  undefined4 uVar1;
  
  while ((int *)param_1[0xc] != (int *)0x0) {
    param_1 = (int *)param_1[0xc];
  }
  uVar1 = FUN_00803d10(param_1,(int)PTR_PTR_0084f0ac);
  if ((char)uVar1 == '\0') {
    return (int *)0x0;
  }
  return param_1;
}

