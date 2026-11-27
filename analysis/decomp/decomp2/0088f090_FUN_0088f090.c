// 0088f090 FUN_0088f090 size=200

void FUN_0088f090(void)

{
  undefined2 *puVar1;
  char cVar2;
  undefined2 uVar3;
  HDC hdc;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_144 [128];
  undefined4 uVar5;
  
  if (DAT_008c3a9c < 1) {
    FUN_00805c1c((int *)&DAT_008c877c,(int)PTR_DAT_0088ef04,1,200);
    DAT_008c3a9c = 1;
    hdc = GetDC((HWND)0x0);
    puVar1 = DAT_008c877c;
    uVar5 = *in_FS_OFFSET;
    *in_FS_OFFSET = auStackY_144 + 0x8c;
    iVar4 = GetDeviceCaps(hdc,0xc);
    cVar2 = (char)iVar4;
    iVar4 = GetDeviceCaps(hdc,0xe);
    *(char *)(puVar1 + 2) = cVar2 * (char)iVar4;
    uVar3 = FUN_008571fc();
    *puVar1 = uVar3;
    uVar3 = FUN_008571f0();
    puVar1[1] = uVar3;
    FUN_00804988((int *)(puVar1 + 3),(undefined4 *)"default");
    *in_FS_OFFSET = uVar5;
    ReleaseDC((HWND)0x0,hdc);
    return;
  }
  return;
}

