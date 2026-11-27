// 0080d800 FUN_0080d800 size=291

void FUN_0080d800(undefined *param_1,undefined *param_2,undefined4 param_3,int *param_4,byte param_5
                 )

{
  PCNZCH pCVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 **ppuVar3;
  undefined **ppuVar4;
  undefined4 uStack_30;
  undefined1 *puStack_2c;
  undefined1 *puStack_28;
  int local_18;
  undefined4 *local_14;
  undefined *local_10;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined *)0x0;
  local_10 = (undefined *)0x0;
  local_14 = (undefined4 *)0x0;
  local_18 = 0;
  puStack_2c = &LAB_0080d923;
  uStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_30;
  local_8 = param_3;
  if ((param_5 & 2) == 0) {
    FUN_008049cc((int *)&local_c,(int)param_1);
    FUN_008049cc((int *)&local_10,(int)param_2);
  }
  else {
    puStack_28 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_008089f8(param_1,(int *)&local_c);
    FUN_008089f8(param_2,(int *)&local_10);
  }
  FUN_008049cc((int *)&local_14,(int)param_1);
  FUN_00804934(param_4);
  do {
    if (local_c == (undefined *)0x0) {
LAB_0080d908:
      *in_FS_OFFSET = uStack_30;
      puStack_28 = &LAB_0080d92a;
      puStack_2c = (undefined1 *)0x80d922;
      FUN_00804958(&local_18,4);
      return;
    }
    pCVar1 = FUN_0080d05c(local_10,local_c);
    if (pCVar1 == (PCNZCH)0x0) {
      FUN_00804bfc(param_4,local_14);
      goto LAB_0080d908;
    }
    FUN_00804e54((int)local_14,1,(uint)(pCVar1 + -1),&local_18);
    FUN_00804cb4(param_4,3);
    ppuVar3 = &local_14;
    iVar2 = FUN_00804bf4((int)param_2);
    FUN_00804e54((int)local_14,(int)(pCVar1 + iVar2),0x7fffffff,(int *)ppuVar3);
    if ((param_5 & 1) == 0) {
      FUN_00804bfc(param_4,local_14);
      goto LAB_0080d908;
    }
    ppuVar4 = &local_c;
    iVar2 = FUN_00804bf4((int)local_10);
    FUN_00804e54((int)local_c,(int)(pCVar1 + iVar2),0x7fffffff,(int *)ppuVar4);
  } while( true );
}

