// 0080cf78 FUN_0080cf78 size=29

int FUN_0080cf78(LPCSTR param_1)

{
  LPSTR pCVar1;
  
  if (DAT_008c574c == '\0') {
    return 1;
  }
  pCVar1 = CharNextA(param_1);
  return (int)pCVar1 - (int)param_1;
}

