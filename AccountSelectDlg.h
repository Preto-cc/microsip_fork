#pragma once

#include "BaseDialog.h"
#include "global.h"
#include "settings.h"

class CAccountSelectDlg : public CBaseDialog
{
public:
	CAccountSelectDlg(CWnd* pParent = NULL);
	virtual ~CAccountSelectDlg();

	enum { IDD = IDD_ACCOUNT_SELECT };

	int GetSelectedAccountId() const { return m_selectedAccountId; }
	void SetAccounts(const CArray<Account, Account&>& accounts, bool includeLocal = false) { m_accounts.Copy(accounts); m_includeLocal = includeLocal; }

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual BOOL OnInitDialog();
	virtual void TabFocusSet() {}
	virtual bool GotoTab(int i, CTabCtrl* tab = NULL) { return false; }
	virtual void ProcessCommand(CString str) {}
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();

	DECLARE_MESSAGE_MAP()

private:
	CComboBox m_comboAccounts;
	CArray<Account, Account&> m_accounts;
	int m_selectedAccountId;
	bool m_includeLocal;
};