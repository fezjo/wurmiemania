// 0081d0c4 FUN_0081d0c4 size=148

int FUN_0081d0c4(int param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  char cVar2;
  undefined *puVar3;
  short *psVar4;
  int iVar5;
  int local_14;
  
  puVar3 = (undefined *)FUN_00803acc(param_2);
  do {
    if (puVar3 == PTR_PTR_00816b04) {
      if (*(int *)(param_1 + 0x74) == 0) {
        iVar5 = FUN_008187b4(param_3);
      }
      else {
        iVar5 = FUN_008186b4(*(int *)(param_1 + 0x74),param_3);
      }
      return iVar5;
    }
    psVar4 = (short *)FUN_0081873c((int)puVar3);
    if ((psVar4 != (short *)0x0) && (iVar5 = (int)*psVar4, -1 < iVar5 + -1)) {
      local_14 = 0;
      do {
        iVar1 = **(int **)(psVar4 + local_14 * 2 + 1);
        cVar2 = FUN_00803ae8(iVar1,param_3);
        if (cVar2 != '\0') {
          return iVar1;
        }
        local_14 = local_14 + 1;
        iVar5 = iVar5 + -1;
      } while (iVar5 != 0);
    }
    puVar3 = (undefined *)FUN_00803b10((int)puVar3);
  } while( true );
}

