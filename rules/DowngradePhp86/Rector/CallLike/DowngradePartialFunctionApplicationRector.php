<?php

declare(strict_types=1);

namespace Rector\DowngradePhp86\Rector\CallLike;

use PhpParser\Node;
use PhpParser\Node\Arg;
use PhpParser\Node\ArgPlaceholder;
use PhpParser\Node\Expr\ArrowFunction;
use PhpParser\Node\Expr\FuncCall;
use PhpParser\Node\Expr\MethodCall;
use PhpParser\Node\Expr\StaticCall;
use PhpParser\Node\Expr\Variable;
use PhpParser\Node\Identifier;
use PhpParser\Node\Param;
use PhpParser\Node\VariadicPlaceholder;
use PHPStan\Reflection\ParameterReflection;
use PHPStan\Reflection\ParametersAcceptorSelector;
use Rector\PhpParser\Node\BetterNodeFinder;
use Rector\Rector\AbstractRector;
use Rector\Reflection\ReflectionResolver;
use Rector\RuleDoc\CodeSample\CodeSample;
use Rector\RuleDoc\RuleDefinition;

/**
 * @see https://wiki.php.net/rfc/partial_function_application_v2
 * @see \Rector\Tests\DowngradePhp86\Rector\CallLike\DowngradePartialFunctionApplicationRector\DowngradePartialFunctionApplicationRectorTest
 */
final class DowngradePartialFunctionApplicationRector extends AbstractRector
{
    public function __construct(
        private readonly ReflectionResolver $reflectionResolver,
        private readonly BetterNodeFinder $betterNodeFinder,
    ) {
    }

    public function getRuleDefinition(): RuleDefinition
    {
        return new RuleDefinition(
            'Replace partial function application with arrow function.',
            [
                new CodeSample(
                    <<<'CODE_SAMPLE'
$replace = str_replace('a', 'b', ?);
CODE_SAMPLE
                    ,
                    <<<'CODE_SAMPLE'
$replace = fn($subject) => str_replace('a', 'b', $subject);
CODE_SAMPLE
                ),
            ]
        );
    }

    /**
     * @return array<class-string<Node>>
     */
    public function getNodeTypes(): array
    {
        return [FuncCall::class, MethodCall::class, StaticCall::class];
    }

    /**
     * @param FuncCall|MethodCall|StaticCall $node
     */
    public function refactor(Node $node): ?Node
    {
        if (! $this->hasArgPlaceholder($node)) {
            return null;
        }

        $parameterReflections = $this->resolveParameterReflections($node);
        $usedNames = $this->resolveUsedVariableNames($node);

        $params = [];
        $positionalArgs = [];
        $namedArgs = [];
        $hasUnpack = false;

        foreach ($node->getRawArgs() as $position => $rawArg) {
            if ($rawArg instanceof Arg) {
                if ($rawArg->name instanceof Identifier) {
                    $namedArgs[] = $rawArg;
                } else {
                    $positionalArgs[] = $rawArg;
                    $hasUnpack = $hasUnpack || $rawArg->unpack;
                }

                continue;
            }

            if ($rawArg instanceof VariadicPlaceholder) {
                $variableName = $this->createUniqueName('args', $usedNames);
                $usedNames[$variableName] = true;

                $variable = new Variable($variableName);
                $params[] = new Param($variable, variadic: true);
                $positionalArgs[] = new Arg($variable, unpack: true);

                continue;
            }

            $parameterReflection = $rawArg->name instanceof Identifier
                ? $this->matchParameterReflectionByName($parameterReflections, $rawArg->name->toString())
                : ($hasUnpack ? null : $parameterReflections[$position] ?? null);

            $preferredName = match (true) {
                $rawArg->name instanceof Identifier => $rawArg->name->toString(),
                $parameterReflection instanceof ParameterReflection && ! $parameterReflection->isVariadic() => $parameterReflection->getName(),
                default => 'arg' . (count($params) + 1),
            };

            $variableName = $this->createUniqueName($preferredName, $usedNames);
            $usedNames[$variableName] = true;

            $variable = new Variable($variableName);
            $byRef = $parameterReflection instanceof ParameterReflection
                && $parameterReflection->passedByReference()
                    ->yes();

            $params[] = new Param($variable, byRef: $byRef);

            if ($rawArg->name instanceof Identifier) {
                $namedArgs[] = new Arg($variable, name: $rawArg->name);
            } else {
                $positionalArgs[] = new Arg($variable);
            }
        }

        // the "..." placeholder is always last, yet argument unpacking must precede named arguments
        $node->args = [...$positionalArgs, ...$namedArgs];

        return new ArrowFunction([
            'params' => $params,
            'expr' => $node,
        ]);
    }

    private function hasArgPlaceholder(FuncCall|MethodCall|StaticCall $call): bool
    {
        return array_any($call->getRawArgs(), static fn (Arg|VariadicPlaceholder|ArgPlaceholder $rawArg): bool => $rawArg instanceof ArgPlaceholder);
    }

    /**
     * @return ParameterReflection[]
     */
    private function resolveParameterReflections(FuncCall|MethodCall|StaticCall $call): array
    {
        $reflection = $this->reflectionResolver->resolveFunctionLikeReflectionFromCall($call);
        if ($reflection === null) {
            return [];
        }

        return ParametersAcceptorSelector::combineAcceptors($reflection->getVariants())->getParameters();
    }

    /**
     * @param ParameterReflection[] $parameterReflections
     */
    private function matchParameterReflectionByName(array $parameterReflections, string $name): ?ParameterReflection
    {
        foreach ($parameterReflections as $parameterReflection) {
            if ($parameterReflection->getName() === $name) {
                return $parameterReflection;
            }
        }

        return null;
    }

    /**
     * @return array<string, true>
     */
    private function resolveUsedVariableNames(FuncCall|MethodCall|StaticCall $call): array
    {
        $usedNames = [
            'this' => true,
        ];

        foreach ($this->betterNodeFinder->findInstanceOf($call, Variable::class) as $variable) {
            if (is_string($variable->name)) {
                $usedNames[$variable->name] = true;
            }
        }

        return $usedNames;
    }

    /**
     * @param array<string, true> $usedNames
     */
    private function createUniqueName(string $name, array $usedNames): string
    {
        $uniqueName = $name;
        $suffix = 2;

        while (isset($usedNames[$uniqueName])) {
            $uniqueName = $name . $suffix;
            ++$suffix;
        }

        return $uniqueName;
    }
}
