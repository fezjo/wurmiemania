// 00837f38 FUN_00837f38 size=147

undefined4 FUN_00837f38(void)

{
  int *piVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  piVar1 = *(int **)(DAT_008c5b5c + 4);
  if ((((piVar1 != (int *)0x0) && (*(char *)((int)piVar1 + 0x1a7) != '\0')) && (piVar1[0x5e] != 0))
     && (iVar2 = FUN_0083f324((int)piVar1), iVar2 != 0)) {
    iVar2 = FUN_0083f324((int)piVar1);
    if ((iVar2 == 1) &&
       (iVar2 = FUN_00819334((undefined4 *)piVar1[0x5e],0), iVar2 == *(int *)(DAT_008c5b5c + 0x38)))
    {
      return 0;
    }
    piVar3 = FUN_00838968((POINT *)(DAT_008c5b5c + 0xc),0);
    while( true ) {
      if (piVar3 == (int *)0x0) {
        return 0;
      }
      if (piVar1 == piVar3) {
        return 0;
      }
      iVar2 = FUN_00819390(piVar1[0x5e],(int)piVar3);
      if (iVar2 != -1) break;
      piVar3 = (int *)piVar3[0xc];
    }
    uVar4 = FUN_0083f338((int)piVar1,iVar2);
  }
  return uVar4;
}

