// 00804f80 FUN_00804f80 size=98

void FUN_00804f80(int *param_1,uint param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  undefined4 *puVar3;
  int iStack_10;
  
  puVar3 = (undefined4 *)0x0;
  if (0 < (int)param_2) {
    iStack_10 = *param_1;
    if ((iStack_10 != 0) && (*(int *)(iStack_10 + -8) == 1)) {
      iStack_10 = iStack_10 + -8;
      FUN_0080277c(&iStack_10,param_2 + 9);
      *param_1 = iStack_10 + 8;
      *(uint *)(iStack_10 + 4) = param_2;
      *(undefined1 *)(param_2 + iStack_10 + 8) = 0;
      return;
    }
    iStack_10 = 0x804fbd;
    puVar3 = FUN_008049f8(param_2);
    puVar1 = (undefined4 *)*param_1;
    if (puVar1 != (undefined4 *)0x0) {
      uVar2 = puVar1[-1];
      if ((int)param_2 <= (int)puVar1[-1]) {
        uVar2 = param_2;
      }
      iStack_10 = 0x804fd5;
      FUN_00802944(puVar1,puVar3,uVar2);
    }
  }
  iStack_10 = 0x804fdc;
  FUN_00804934(param_1);
  *param_1 = (int)puVar3;
  return;
}

