// 00834a68 FUN_00834a68 size=235

void FUN_00834a68(int param_1,HWND param_2,int param_3,ULONG_PTR param_4,ushort param_5)

{
  char cVar1;
  undefined4 uVar2;
  LPCSTR lpszHelp;
  int *in_FS_OFFSET;
  uint uCommand;
  int iVar3;
  int iStack_30;
  undefined1 *puStack_2c;
  int iStack_28;
  undefined *local_18;
  undefined4 *local_14;
  char *local_10;
  int local_c;
  undefined4 local_8;
  
  iStack_28 = (int)register0x00000010 + -4;
  local_10 = (char *)0x0;
  local_14 = (undefined4 *)0x0;
  local_18 = (undefined *)0x0;
  puStack_2c = &LAB_00834b53;
  iStack_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = (int)&iStack_30;
  iVar3 = 0x834a9a;
  local_c = param_3;
  local_8 = param_2;
  uVar2 = FUN_00834ce0(param_1);
  if ((char)uVar2 != '\0') {
    if ((((param_5 == 0x102) || (param_5 == 0x105)) || (param_5 == 0x201)) ||
       (((param_5 == 10 || (param_5 == 8)) || ((param_5 == 1 || (param_5 == 0x101)))))) {
      iVar3 = 0;
      FUN_00808c08((uint)param_5,(int *)&local_10);
      cVar1 = FUN_00834c38(param_1,'\x01',local_10,iVar3);
    }
    else {
      cVar1 = '\x01';
    }
    if (cVar1 != '\0') {
      *(undefined1 *)(param_1 + 0x10) = 1;
      FUN_00808c08((uint)param_5,(int *)&local_14);
      FUN_00804988((int *)(param_1 + 0x14),local_14);
      uCommand = (uint)param_5;
      FUN_0083439c(param_1,local_c,(int *)&local_18);
      lpszHelp = FUN_00804df4(local_18);
      WinHelpA(local_8,lpszHelp,uCommand,param_4);
    }
  }
  *in_FS_OFFSET = iVar3;
  puStack_2c = &LAB_00834b5a;
  iStack_30 = 0x834b52;
  FUN_00804958((int *)&local_18,3);
  return;
}

