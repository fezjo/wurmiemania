// 0083a748 FUN_0083a748 size=194

void FUN_0083a748(int *param_1,char param_2,int param_3)

{
  undefined4 uVar1;
  int *piVar2;
  tagPOINT tStack_1c;
  LONG LStack_14;
  LONG LStack_10;
  
  uVar1 = FUN_00803d10(param_1,(int)PTR_PTR_0084f0ac);
  if (((char)uVar1 != '\0') && (*(char *)((int)param_1 + 0x9b) != '\x01')) {
    piVar2 = FUN_0080c468((int *)PTR_DAT_00816994,'\x01',(undefined4 *)PTR_PTR_008c3f04);
    FUN_00804350((int)piVar2);
  }
  FUN_0083b288(param_1);
  if ((DAT_008c5b58 == 0) || (DAT_008c5b58 == -1)) {
    DAT_008c5b58 = 0;
    if ((*(byte *)(param_1 + 0x15) & 1) != 0) {
      GetCursorPos(&tStack_1c);
      FUN_00839c00(param_1,&tStack_1c.x,&LStack_14);
      tStack_1c.x = LStack_14;
      tStack_1c.y = LStack_10;
      uVar1 = FUN_0080767c((undefined2 *)&tStack_1c);
      FUN_0083b254((int)param_1,0x202,0,uVar1);
    }
    if (param_3 < 0) {
      param_3 = *(int *)(DAT_008c5b3c + 8);
    }
    if (DAT_008c5b58 != -1) {
      FUN_0083840c(param_1,param_2,param_3);
    }
  }
  return;
}

