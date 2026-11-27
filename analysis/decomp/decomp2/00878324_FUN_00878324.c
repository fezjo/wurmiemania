// 00878324 FUN_00878324 size=165

undefined4 FUN_00878324(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  undefined4 in_ECX;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar3;
  
  uVar3 = 0;
  piVar1 = *(int **)(param_1 + 0x6c);
  if (piVar1 != (int *)0x0) {
    if ((char)piVar1[0xf] == '\x01') {
      uVar3 = FUN_008759d4(piVar1,param_2);
      in_ECX = extraout_ECX;
    }
    else if ((char)piVar1[0xf] == '\x02') {
      uVar3 = FUN_008759d4(piVar1,param_2);
      return uVar3;
    }
  }
  if ((char)uVar3 == '\0') {
    if ((*(int *)(param_1 + 0x74) != 0) && (*PTR_DAT_008c3b98 == '\0')) {
      iVar2 = FUN_008777a4(*(int *)(*(int *)(param_1 + 0x74) + 0x18));
      FUN_008767c8(iVar2,param_2,*(int *)(param_1 + 0x74));
      FUN_0086b9fc();
      in_ECX = extraout_ECX_00;
    }
    FUN_00877ce4(*(int *)(param_1 + 0x18),param_2,in_ECX);
    iVar2 = FUN_008777a4(*(int *)(param_1 + 0x18));
    if ((*(char *)(iVar2 + 0x22) == '\0') && (*(char *)(param_1 + 0x24) == '\0')) {
      FUN_0086ee04(*(int *)(param_2 + 0x5c));
    }
    piVar1 = *(int **)(param_1 + 0x6c);
    if ((piVar1 != (int *)0x0) && ((char)piVar1[0xf] == '\0')) {
      uVar3 = FUN_008759d4(piVar1,param_2);
    }
  }
  return uVar3;
}

