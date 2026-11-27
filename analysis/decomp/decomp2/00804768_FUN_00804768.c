// 00804768 FUN_00804768 size=45

/* WARNING: Unable to track spacebase fully for stack */

bool FUN_00804768(void)

{
  int iVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  
  iVar1 = DAT_008c2000;
  LOCK();
  DAT_008c2000 = 0;
  UNLOCK();
  puVar3 = DAT_008c5634;
  puVar4 = &DAT_008c5634;
  for (iVar2 = 0xb; iVar2 != 0; iVar2 = iVar2 + -1) {
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
  }
  return (bool)('\x01' - (iVar1 != 0));
}

