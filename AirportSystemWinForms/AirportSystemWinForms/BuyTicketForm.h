#pragma once

#include <msclr\marshal_cppstd.h>
#include "Airport.h"
#include "StringUtils.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace msclr::interop;

namespace AirportSystemWinForms {

    public ref class BuyTicketForm : public System::Windows::Forms::Form
    {
    public:
        BuyTicketForm(Airport* airportPtr)
        {
            InitializeComponent();
            airport = airportPtr;
            this->Text = L"\u041f\u043e\u043a\u0443\u043f\u043a\u0430 \u0431\u0438\u043b\u0435\u0442\u0430";
            this->StartPosition = FormStartPosition::CenterParent;
            LoadTariffs();
        }

    protected:
        ~BuyTicketForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        Airport* airport;
        System::Windows::Forms::Label^ tariffLabel;
        System::Windows::Forms::ComboBox^ tariffComboBox;
        System::Windows::Forms::Label^ nameLabel;
        System::Windows::Forms::TextBox^ nameTextBox;
        System::Windows::Forms::Label^ passportLabel;
        System::Windows::Forms::TextBox^ passportTextBox;
        System::Windows::Forms::Button^ okButton;
        System::Windows::Forms::Button^ cancelButton;
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->tariffLabel = gcnew System::Windows::Forms::Label();
            this->tariffComboBox = gcnew System::Windows::Forms::ComboBox();
            this->nameLabel = gcnew System::Windows::Forms::Label();
            this->nameTextBox = gcnew System::Windows::Forms::TextBox();
            this->passportLabel = gcnew System::Windows::Forms::Label();
            this->passportTextBox = gcnew System::Windows::Forms::TextBox();
            this->okButton = gcnew System::Windows::Forms::Button();
            this->cancelButton = gcnew System::Windows::Forms::Button();
            this->SuspendLayout();

            // tariffLabel
            this->tariffLabel->AutoSize = true;
            this->tariffLabel->Location = System::Drawing::Point(30, 30);
            this->tariffLabel->Name = L"tariffLabel";
            this->tariffLabel->Size = System::Drawing::Size(42, 13);
            this->tariffLabel->TabIndex = 0;
            this->tariffLabel->Text = L"\u0422\u0430\u0440\u0438\u0444:";

            // tariffComboBox
            this->tariffComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->tariffComboBox->FormattingEnabled = true;
            this->tariffComboBox->Location = System::Drawing::Point(120, 27);
            this->tariffComboBox->Name = L"tariffComboBox";
            this->tariffComboBox->Size = System::Drawing::Size(350, 21);
            this->tariffComboBox->TabIndex = 1;

            // nameLabel
            this->nameLabel->AutoSize = true;
            this->nameLabel->Location = System::Drawing::Point(30, 70);
            this->nameLabel->Name = L"nameLabel";
            this->nameLabel->Size = System::Drawing::Size(112, 13);
            this->nameLabel->TabIndex = 2;
            this->nameLabel->Text = L"\u0418\u043c\u044f \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u0430:";

            // nameTextBox
            this->nameTextBox->Location = System::Drawing::Point(120, 67);
            this->nameTextBox->Name = L"nameTextBox";
            this->nameTextBox->Size = System::Drawing::Size(350, 20);
            this->nameTextBox->TabIndex = 3;

            // passportLabel
            this->passportLabel->AutoSize = true;
            this->passportLabel->Location = System::Drawing::Point(30, 110);
            this->passportLabel->Name = L"passportLabel";
            this->passportLabel->Size = System::Drawing::Size(125, 13);
            this->passportLabel->TabIndex = 4;
            this->passportLabel->Text = L"\u041f\u0430\u0441\u043f\u043e\u0440\u0442 (10 \u0446\u0438\u0444\u0440):";

            // passportTextBox
            this->passportTextBox->Location = System::Drawing::Point(120, 107);
            this->passportTextBox->Name = L"passportTextBox";
            this->passportTextBox->Size = System::Drawing::Size(350, 20);
            this->passportTextBox->TabIndex = 5;
            this->passportTextBox->MaxLength = 10;
            this->passportTextBox->KeyPress += gcnew KeyPressEventHandler(this, &BuyTicketForm::passportTextBox_KeyPress);

            // okButton
            this->okButton->Location = System::Drawing::Point(200, 150);
            this->okButton->Name = L"okButton";
            this->okButton->Size = System::Drawing::Size(100, 30);
            this->okButton->TabIndex = 6;
            this->okButton->Text = L"\u041a\u0443\u043f\u0438\u0442\u044c \u0431\u0438\u043b\u0435\u0442";
            this->okButton->UseVisualStyleBackColor = true;
            this->okButton->Click += gcnew System::EventHandler(this, &BuyTicketForm::okButton_Click);

            // cancelButton
            this->cancelButton->Location = System::Drawing::Point(320, 150);
            this->cancelButton->Name = L"cancelButton";
            this->cancelButton->Size = System::Drawing::Size(100, 30);
            this->cancelButton->TabIndex = 7;
            this->cancelButton->Text = L"\u041e\u0442\u043c\u0435\u043d\u0430";
            this->cancelButton->UseVisualStyleBackColor = true;
            this->cancelButton->Click += gcnew System::EventHandler(this, &BuyTicketForm::cancelButton_Click);

            // BuyTicketForm
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(500, 210);
            this->Controls->Add(this->cancelButton);
            this->Controls->Add(this->okButton);
            this->Controls->Add(this->passportTextBox);
            this->Controls->Add(this->passportLabel);
            this->Controls->Add(this->nameTextBox);
            this->Controls->Add(this->nameLabel);
            this->Controls->Add(this->tariffComboBox);
            this->Controls->Add(this->tariffLabel);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"BuyTicketForm";
            this->Text = L"\u041f\u043e\u043a\u0443\u043f\u043a\u0430 \u0431\u0438\u043b\u0435\u0442\u0430";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        void LoadTariffs()
        {
            tariffComboBox->Items->Clear();
            auto tariffs = airport->getTariffs();

            if (tariffs.empty())
            {
                tariffComboBox->Items->Add(L"\u041d\u0435\u0442 \u0434\u043e\u0441\u0442\u0443\u043f\u043d\u044b\u0445 \u0442\u0430\u0440\u0438\u0444\u043e\u0432");
                tariffComboBox->Enabled = false;
                return;
            }

            tariffComboBox->Enabled = true;

            for (size_t i = 0; i < tariffs.size(); i++)
            {
                Tariff* tariff = tariffs[i];

                String^ dest = marshal_as<String^>(tariff->destination);
                String^ sClass = Utf8ToManagedString(serviceClassToString(tariff->serviceClass));
                String^ price = tariff->price.ToString("F2");

                String^ item = String::Format(L"{0} | {1} | {2} \u0440\u0443\u0431.", dest, sClass, price);
                tariffComboBox->Items->Add(item);
            }

            if (tariffs.size() > 0)
                tariffComboBox->SelectedIndex = 0;
        }

        void okButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (airport->getTariffsCount() == 0)
            {
                MessageBox::Show(L"\u041d\u0435\u0442 \u0434\u043e\u0441\u0442\u0443\u043f\u043d\u044b\u0445 \u0442\u0430\u0440\u0438\u0444\u043e\u0432 \u0434\u043b\u044f \u043f\u043e\u043a\u0443\u043f\u043a\u0438!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (tariffComboBox->SelectedIndex == -1)
            {
                MessageBox::Show(L"\u0412\u044b\u0431\u0435\u0440\u0438\u0442\u0435 \u0442\u0430\u0440\u0438\u0444!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (String::IsNullOrWhiteSpace(nameTextBox->Text))
            {
                MessageBox::Show(L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u0438\u043c\u044f \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u0430!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (String::IsNullOrWhiteSpace(passportTextBox->Text))
            {
                MessageBox::Show(L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u043f\u0430\u0441\u043f\u043e\u0440\u0442\u043d\u044b\u0435 \u0434\u0430\u043d\u043d\u044b\u0435!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            std::string name = marshal_as<std::string>(nameTextBox->Text);
            std::string passport = marshal_as<std::string>(passportTextBox->Text);

            if (!isValidName(name))
            {
                MessageBox::Show(L"\u0418\u043c\u044f \u0434\u043e\u043b\u0436\u043d\u043e \u043d\u0430\u0447\u0438\u043d\u0430\u0442\u044c\u0441\u044f \u0441 \u0437\u0430\u0433\u043b\u0430\u0432\u043d\u043e\u0439 \u0440\u0443\u0441\u0441\u043a\u043e\u0439 \u0431\u0443\u043a\u0432\u044b \u0438 \u0441\u043e\u0434\u0435\u0440\u0436\u0430\u0442\u044c \u0442\u043e\u043b\u044c\u043a\u043e \u0440\u0443\u0441\u0441\u043a\u0438\u0435 \u0431\u0443\u043a\u0432\u044b!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430 \u0432 \u0438\u043c\u0435\u043d\u0438", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (!isValidPassport(passport))
            {
                MessageBox::Show(L"\u041f\u0430\u0441\u043f\u043e\u0440\u0442\u043d\u044b\u0435 \u0434\u0430\u043d\u043d\u044b\u0435 \u0434\u043e\u043b\u0436\u043d\u044b \u0441\u043e\u0434\u0435\u0440\u0436\u0430\u0442\u044c \u0440\u043e\u0432\u043d\u043e 10 \u0446\u0438\u0444\u0440!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430 \u0432 \u043f\u0430\u0441\u043f\u043e\u0440\u0442\u043d\u044b\u0445 \u0434\u0430\u043d\u043d\u044b\u0445", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (airport->isPassportExists(passport))
            {
                std::string existingName = airport->getPassengerNameByPassport(passport);
                if (existingName != name)
                {
                    String^ msg = String::Format(L"\u042d\u0442\u043e\u0442 \u043d\u043e\u043c\u0435\u0440 \u043f\u0430\u0441\u043f\u043e\u0440\u0442\u0430 \u0443\u0436\u0435 \u0437\u0430\u0440\u0435\u0433\u0438\u0441\u0442\u0440\u0438\u0440\u043e\u0432\u0430\u043d \u043d\u0430 \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u0430 \"{0}\". \u041e\u0434\u0438\u043d \u043f\u0430\u0441\u043f\u043e\u0440\u0442 \u043d\u0435 \u043c\u043e\u0436\u0435\u0442 \u043f\u0440\u0438\u043d\u0430\u0434\u043b\u0435\u0436\u0430\u0442\u044c \u0434\u0432\u0443\u043c \u0440\u0430\u0437\u043d\u044b\u043c \u043b\u044e\u0434\u044f\u043c.",
                        marshal_as<String^>(existingName));
                    MessageBox::Show(msg, L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                    return;
                }
            }

            auto tariffs = airport->getTariffs();
            Tariff* selectedTariff = tariffs[tariffComboBox->SelectedIndex];

            airport->buyTicket(selectedTariff->destination, selectedTariff->serviceClass, name, passport);

            String^ successMessage = String::Format(L"\u0411\u0438\u043b\u0435\u0442 \u0443\u0441\u043f\u0435\u0448\u043d\u043e \u043f\u0440\u0438\u043e\u0431\u0440\u0435\u0442\u0435\u043d!\n\n\u0421\u0442\u043e\u0438\u043c\u043e\u0441\u0442\u044c: {0:F2} \u0440\u0443\u0431.",
                selectedTariff->price);

            MessageBox::Show(successMessage, L"\u0423\u0441\u043f\u0435\u0448\u043d\u043e", MessageBoxButtons::OK, MessageBoxIcon::Information);

            this->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->Close();
        }

        void cancelButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }

        void passportTextBox_KeyPress(System::Object^ sender, KeyPressEventArgs^ e)
        {
            if (!Char::IsDigit(e->KeyChar) && !Char::IsControl(e->KeyChar))
            {
                e->Handled = true;
            }
        }

    protected:
        virtual void OnShown(EventArgs^ e) override
        {
            Form::OnShown(e);
            if (airport->getTariffsCount() > 0)
            {
                nameTextBox->Focus();
            }
        }
    };
}