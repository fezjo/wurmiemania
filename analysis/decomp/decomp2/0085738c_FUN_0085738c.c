// 0085738c FUN_0085738c size=90

void FUN_0085738c(int param_1)

{
  HCURSOR pHVar1;
  int iVar2;
  undefined4 *puVar3;
  HINSTANCE hInstance;
  
  pHVar1 = LoadCursorA((HINSTANCE)0x0,&DAT_00007f00);
  *(HCURSOR *)(param_1 + 0x60) = pHVar1;
  iVar2 = -0x16;
  puVar3 = &DAT_008c2de8;
  do {
    if (((iVar2 < -0x11) || (-0xc < iVar2)) && (iVar2 != -0x15)) {
      hInstance = (HINSTANCE)0x0;
    }
    else {
      hInstance = DAT_008c5664;
    }
    pHVar1 = LoadCursorA(hInstance,(LPCSTR)*puVar3);
    FUN_00857444(param_1,iVar2,pHVar1);
    iVar2 = iVar2 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar2 != -1);
  return;
}

