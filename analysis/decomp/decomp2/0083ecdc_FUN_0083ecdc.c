// 0083ecdc FUN_0083ecdc size=135

void FUN_0083ecdc(int *param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  HBRUSH hbr;
  char cVar4;
  undefined1 *puVar5;
  RECT local_1c;
  
  iVar1 = FUN_00831b1c();
  uVar2 = FUN_00831bfc(iVar1);
  if ((((char)uVar2 == '\0') || (param_1[0xc] == 0)) || ((*(byte *)((int)param_1 + 0x52) & 4) == 0))
  {
    if (((char)param_1[0x7e] == '\0') || (*(int *)(param_2 + 4) == *(int *)(param_2 + 8))) {
      hbr = (HBRUSH)FUN_00825648(param_1[0x5c]);
      (**(code **)(*param_1 + 0x44))(param_1,&local_1c);
      FillRect(*(HDC *)(param_2 + 4),&local_1c,hbr);
    }
  }
  else {
    puVar5 = (undefined1 *)0x0;
    cVar4 = '\0';
    uVar2 = 0;
    iVar3 = FUN_00840888(param_1);
    FUN_00831cfc(iVar1,iVar3,*(undefined4 *)(param_2 + 4),uVar2,cVar4,puVar5);
  }
  *(undefined4 *)(param_2 + 0xc) = 1;
  return;
}

