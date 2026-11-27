// 00822b1c FUN_00822b1c size=152

undefined1 * FUN_00822b1c(void)

{
  undefined4 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined4 in_stack_00000004;
  undefined4 in_stack_00000008;
  
  if (DAT_008c5884 == (undefined1 *)0x0) {
    puVar1 = VirtualAlloc((LPVOID)0x0,0x1000,0x1000,0x40);
    *puVar1 = DAT_008c5880;
    FUN_00802944((undefined4 *)&DAT_008c24c4,puVar1 + 1,2);
    iVar2 = FUN_00822b14((int)puVar1 + 5,0x822af4);
    *(int *)((int)puVar1 + 6) = iVar2;
    puVar3 = (undefined1 *)((int)puVar1 + 10);
    do {
      puVar4 = puVar3;
      *puVar4 = 0xe8;
      iVar2 = FUN_00822b14((int)puVar4,(int)(puVar1 + 1));
      *(int *)(puVar4 + 1) = iVar2;
      *(undefined1 **)(puVar4 + 5) = DAT_008c5884;
      puVar3 = puVar4 + 0xd;
      DAT_008c5884 = puVar4;
    } while ((int)(puVar4 + 0xd) - (int)puVar1 < 0xffc);
    DAT_008c5880 = puVar1;
  }
  puVar3 = DAT_008c5884;
  puVar1 = (undefined4 *)(DAT_008c5884 + 5);
  DAT_008c5884 = (undefined1 *)*(undefined4 *)(DAT_008c5884 + 5);
  *puVar1 = in_stack_00000004;
  *(undefined4 *)(puVar3 + 9) = in_stack_00000008;
  return puVar3;
}

