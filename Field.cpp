class Field {
private:
    FieldType type;

public:
    Field(FieldType type = FLOOR) {
        this->type = type;
    }

    FieldType getType() const {
        return type;
    }

    void setType(FieldType newType) {
        type = newType;
    }
};
