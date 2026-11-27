// 0085b3a0 FUN_0085b3a0 size=180

void FUN_0085b3a0(void)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  undefined4 *puVar5;
  
  FUN_00802944(&PTR_DAT_008c2fd0,(undefined4 *)&DAT_008c6c70,0x2c0);
  iVar3 = 0x60;
  puVar5 = (undefined4 *)&DAT_008c6f30;
  do {
    FUN_00802944((undefined4 *)&DAT_008c3280,puVar5,0x10);
    puVar5 = puVar5 + 4;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  iVar3 = 0;
  do {
    FUN_00802944(&PTR_DAT_008c2fd0,(undefined4 *)(&DAT_008c6c70 + (iVar3 * 8 + 0x8c) * 0x10),0x80);
    iVar1 = 0;
    do {
      *(int *)((iVar3 * 8 + 0x8c + iVar1) * 0x10 + 0x8c6c7c) = (iVar3 + 1) * 0x100;
      iVar1 = iVar1 + 1;
    } while (iVar1 != 8);
    iVar3 = iVar3 + 1;
  } while (iVar3 != 3);
  iVar3 = DAT_008c6f24 + 1;
  uVar4 = 0x2c;
  piVar2 = &DAT_008c6f34;
  do {
    *piVar2 = iVar3;
    if (uVar4 < 0x8c) {
      iVar3 = iVar3 + 1;
    }
    else {
      iVar3 = iVar3 + 4;
    }
    uVar4 = uVar4 + 1;
    piVar2 = piVar2 + 4;
  } while (uVar4 != 0xa4);
  return;
}

