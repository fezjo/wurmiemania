// 0086d8b4 FUN_0086d8b4 size=22

void FUN_0086d8b4(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  while( true ) {
    iVar1 = glGetError();
    if ((iVar1 == 0) || (5 < iVar2)) break;
    iVar2 = iVar2 + 1;
  }
  return;
}

