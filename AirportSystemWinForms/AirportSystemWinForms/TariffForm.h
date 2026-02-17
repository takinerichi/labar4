#pragma once

#include <msclr\marshal_cppstd.h>
#include "Airport.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace msclr::interop;

namespace AirportSystemWinForms {

    public ref class TariffForm : public System::Windows::Forms::Form
    {
    public:
        TariffForm(Airport* airportPtr)
        {
            InitializeComponent();
            airport = airportPtr;
            editIndex = static_cast<size_t>(-1);
            this->Text = L"\u0414\u043e\u0431\u0430\u0432\u043b\u0435\u043d\u0438\u0435 \u0442\u0430\u0440\u0438\u0444\u0430";
            this->StartPosition = FormStartPosition::CenterParent;
        }

        TariffForm(Airport* airportPtr, size_t index)
        {
            InitializeComponent();
            airport = airportPtr;
            editIndex = index;
            auto tariffs = airport->getTariffs();
            if (editIndex < tariffs.size())
            {
                Tariff* t = tariffs[editIndex];
                destinationTextBox->Text = marshal_as<String^>(t->destination);
                classComboBox->SelectedIndex = static_cast<int>(t->serviceClass);
                priceTextBox->Text = t->price.ToString("F2");
            }
            this->Text = L"\u0420\u0435\u0434\u0430\u043a\u0442\u0438\u0440\u043e\u0432\u0430\u043d\u0438\u0435 \u0442\u0430\u0440\u0438\u0444\u0430";
            this->StartPosition = FormStartPosition::CenterParent;
        }

    protected:
        ~TariffForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        Airport* airport;
        size_t editIndex;
        System::Windows::Forms::Label^ destinationLabel;
        System::Windows::Forms::TextBox^ destinationTextBox;
        System::Windows::Forms::Label^ classLabel;
        System::Windows::Forms::ComboBox^ classComboBox;
        System::Windows::Forms::Label^ priceLabel;
        System::Windows::Forms::TextBox^ priceTextBox;
        System::Windows::Forms::Button^ okButton;
        System::Windows::Forms::Button^ cancelButton;
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->destinationLabel = gcnew System::Windows::Forms::Label();
            this->destinationTextBox = gcnew System::Windows::Forms::TextBox();
            this->classLabel = gcnew System::Windows::Forms::Label();
            this->classComboBox = gcnew System::Windows::Forms::ComboBox();
            this->priceLabel = gcnew System::Windows::Forms::Label();
            this->priceTextBox = gcnew System::Windows::Forms::TextBox();
            this->okButton = gcnew System::Windows::Forms::Button();
            this->cancelButton = gcnew System::Windows::Forms::Button();
            this->SuspendLayout();

            // destinationLabel
            this->destinationLabel->AutoSize = true;
            this->destinationLabel->Location = System::Drawing::Point(30, 30);
            this->destinationLabel->Name = L"destinationLabel";
            this->destinationLabel->Size = System::Drawing::Size(78, 13);
            this->destinationLabel->TabIndex = 0;
            this->destinationLabel->Text = L"\u041d\u0430\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u0435:";

            // destinationTextBox
            this->destinationTextBox->Location = System::Drawing::Point(120, 27);
            this->destinationTextBox->Name = L"destinationTextBox";
            this->destinationTextBox->Size = System::Drawing::Size(200, 20);
            this->destinationTextBox->TabIndex = 1;

            // classLabel
            this->classLabel->AutoSize = true;
            this->classLabel->Location = System::Drawing::Point(30, 70);
            this->classLabel->Name = L"classLabel";
            this->classLabel->Size = System::Drawing::Size(100, 13);
            this->classLabel->TabIndex = 2;
            this->classLabel->Text = L"\u041a\u043b\u0430\u0441\u0441 \u043e\u0431\u0441\u043b\u0443\u0436\u0438\u0432\u0430\u043d\u0438\u044f:";

            // classComboBox
            this->classComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
            this->classComboBox->Items->AddRange(gcnew cli::array<System::Object^>(3) {
                L"\u042d\u043a\u043e\u043d\u043e\u043c", L"\u0411\u0438\u0437\u043d\u0435\u0441", L"\u041f\u0435\u0440\u0432\u044b\u0439"
            });
            this->classComboBox->Location = System::Drawing::Point(120, 67);
            this->classComboBox->Name = L"classComboBox";
            this->classComboBox->Size = System::Drawing::Size(200, 21);
            this->classComboBox->TabIndex = 3;
            this->classComboBox->SelectedIndex = 0;

            // priceLabel
            this->priceLabel->AutoSize = true;
            this->priceLabel->Location = System::Drawing::Point(30, 110);
            this->priceLabel->Name = L"priceLabel";
            this->priceLabel->Size = System::Drawing::Size(62, 13);
            this->priceLabel->TabIndex = 4;
            this->priceLabel->Text = L"\u0426\u0435\u043d\u0430 (\u0440\u0443\u0431.):";

            // priceTextBox
            this->priceTextBox->Location = System::Drawing::Point(120, 107);
            this->priceTextBox->Name = L"priceTextBox";
            this->priceTextBox->Size = System::Drawing::Size(200, 20);
            this->priceTextBox->TabIndex = 5;

            // okButton
            this->okButton->Location = System::Drawing::Point(120, 150);
            this->okButton->Name = L"okButton";
            this->okButton->Size = System::Drawing::Size(80, 30);
            this->okButton->TabIndex = 6;
            this->okButton->Text = L"OK";
            this->okButton->UseVisualStyleBackColor = true;
            this->okButton->Click += gcnew System::EventHandler(this, &TariffForm::okButton_Click);

            // cancelButton
            this->cancelButton->Location = System::Drawing::Point(220, 150);
            this->cancelButton->Name = L"cancelButton";
            this->cancelButton->Size = System::Drawing::Size(80, 30);
            this->cancelButton->TabIndex = 7;
            this->cancelButton->Text = L"\u041e\u0442\u043c\u0435\u043d\u0430";
            this->cancelButton->UseVisualStyleBackColor = true;
            this->cancelButton->Click += gcnew System::EventHandler(this, &TariffForm::cancelButton_Click);

            // TariffForm
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(350, 200);
            this->Controls->Add(this->cancelButton);
            this->Controls->Add(this->okButton);
            this->Controls->Add(this->priceTextBox);
            this->Controls->Add(this->priceLabel);
            this->Controls->Add(this->classComboBox);
            this->Controls->Add(this->classLabel);
            this->Controls->Add(this->destinationTextBox);
            this->Controls->Add(this->destinationLabel);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"TariffForm";
            this->Text = L"\u0414\u043e\u0431\u0430\u0432\u043b\u0435\u043d\u0438\u0435 \u0442\u0430\u0440\u0438\u0444\u0430";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        void okButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            if (String::IsNullOrWhiteSpace(destinationTextBox->Text))
            {
                MessageBox::Show(L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u043d\u0430\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u0435!", L"\u041e\u0448\u0438\u0431\u043a\u0430",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (String::IsNullOrWhiteSpace(priceTextBox->Text))
            {
                MessageBox::Show(L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u0446\u0435\u043d\u0443!", L"\u041e\u0448\u0438\u0431\u043a\u0430",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            std::string destination = marshal_as<std::string>(destinationTextBox->Text);
            ServiceClass sClass = static_cast<ServiceClass>(classComboBox->SelectedIndex);

            double price;
            try
            {
                price = Double::Parse(priceTextBox->Text);
            }
            catch (Exception^)
            {
                MessageBox::Show(L"\u0412\u0432\u0435\u0434\u0438\u0442\u0435 \u043a\u043e\u0440\u0440\u0435\u043a\u0442\u043d\u0443\u044e \u0446\u0435\u043d\u0443!", L"\u041e\u0448\u0438\u0431\u043a\u0430",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (!isValidPrice(price))
            {
                MessageBox::Show(L"\u0426\u0435\u043d\u0430 \u0434\u043e\u043b\u0436\u043d\u0430 \u0431\u044b\u0442\u044c \u043e\u0442 0.01 \u0434\u043e 1,000,000 \u0440\u0443\u0431\u043b\u0435\u0439!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (editIndex != static_cast<size_t>(-1))
            {
                airport->updateTariff(editIndex, destination, sClass, price);
            }
            else
            {
                airport->addTariff(destination, sClass, price);
            }

            this->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->Close();
        }

        void cancelButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            this->Close();
        }
    };
}