#pragma once  // Evita que este arquivo seja incluído mais de uma vez na compilação

class Actor;  // declaração antecipada: só usamos referência

class Potion {  // Declara a classe Potion, uma interface (contrato): define o que toda poção precisa saber fazer
public:  // Membros públicos: qualquer código que use a classe pode acessá-los
    virtual ~Potion() = default;  // Destrutor virtual: apagar uma poção pela classe base chama o destrutor da classe filha
    virtual bool canApply(const Actor &target) const = 0;  // a regra de uso é de CADA poção
    virtual void apply(Actor &target) const = 0;  // Método virtual puro: cada poção define o seu efeito (= 0 obriga a classe filha a implementar)
};