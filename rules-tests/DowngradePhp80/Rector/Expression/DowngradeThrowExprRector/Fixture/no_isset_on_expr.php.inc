<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

final class NoIssetOnExpr
{
    public function run($backedEnumClassName, $backedEnumValue)
    {
        return $backedEnumClassName::tryFrom($backedEnumValue) ?? throw new \Symfony\Component\DependencyInjection\Exception\RuntimeException(sprintf('Enum value "%s" is not backed by "%s".', $backedEnumValue, $backedEnumClassName));
    }
}

?>
-----
<?php

namespace Rector\Tests\DowngradePhp80\Rector\Expression\DowngradeThrowExprRector\Fixture;

final class NoIssetOnExpr
{
    public function run($backedEnumClassName, $backedEnumValue)
    {
        $result = $backedEnumClassName::tryFrom($backedEnumValue);
        if ($result === null) {
            throw new \Symfony\Component\DependencyInjection\Exception\RuntimeException(sprintf('Enum value "%s" is not backed by "%s".', $backedEnumValue, $backedEnumClassName));
        }
        return $result;
    }
}

?>
