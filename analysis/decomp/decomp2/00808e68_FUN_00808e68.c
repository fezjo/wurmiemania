// 00808e68 FUN_00808e68 size=58

undefined1 FUN_00808e68(undefined4 *param_1,int param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  
  if (-1 < param_2) {
    iVar2 = param_2 + 1;
    do {
      bVar1 = FUN_00808ad0(*(undefined **)(param_4 + -4),(undefined *)*param_1);
      if (bVar1) {
        return 1;
      }
      param_1 = param_1 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  return 0;
}

